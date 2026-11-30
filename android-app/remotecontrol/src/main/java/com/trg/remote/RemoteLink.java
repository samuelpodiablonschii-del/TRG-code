package com.trg.remote;

import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.EOFException;
import java.io.IOException;
import java.net.Socket;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.security.SecureRandom;
import java.util.Arrays;
import javax.crypto.Cipher;
import javax.crypto.Mac;
import javax.crypto.SecretKeyFactory;
import javax.crypto.spec.GCMParameterSpec;
import javax.crypto.spec.PBEKeySpec;
import javax.crypto.spec.SecretKeySpec;

final class RemoteLink {
    private static final byte[] MAGIC = "TRGRC001".getBytes(StandardCharsets.US_ASCII);
    private static final int ITERATIONS = 250000;
    private static final int MAX_PACKET = 5 * 1024 * 1024;
    private static final int MAX_TEXT_BYTES = 4096;

    private final Socket socket;
    private final DataInputStream input;
    private final DataOutputStream output;
    private final SecretKeySpec aesKey;
    private final SecureRandom random = new SecureRandom();

    private RemoteLink(Socket socket, byte[] key) throws IOException {
        this.socket = socket;
        input = new DataInputStream(socket.getInputStream());
        output = new DataOutputStream(socket.getOutputStream());
        aesKey = new SecretKeySpec(key, "AES");
        socket.setTcpNoDelay(true);
        socket.setKeepAlive(true);
    }

    static RemoteLink connect(Socket socket, String password) throws Exception {
        DataInputStream in = new DataInputStream(socket.getInputStream());
        DataOutputStream out = new DataOutputStream(socket.getOutputStream());
        byte[] magic = new byte[MAGIC.length];
        in.readFully(magic);
        if (!MessageDigest.isEqual(magic, MAGIC)) throw new IOException("Not a TRG Remote host");

        byte[] salt = new byte[16];
        byte[] challenge = new byte[32];
        in.readFully(salt);
        in.readFully(challenge);
        byte[] key = deriveKey(password, salt);
        String challengeHex = hex(challenge);
        byte[] proof = hmac(key, concat(
                "TRG-REMOTE-CLIENT:".getBytes(StandardCharsets.US_ASCII),
                challengeHex.getBytes(StandardCharsets.US_ASCII)));
        out.write(proof);
        out.flush();

        byte[] serverProof = new byte[32];
        in.readFully(serverProof);
        byte[] expected = hmac(key, concat(
                "TRG-REMOTE-SERVER:".getBytes(StandardCharsets.US_ASCII),
                challengeHex.getBytes(StandardCharsets.US_ASCII)));
        if (!MessageDigest.isEqual(serverProof, expected)) {
            Arrays.fill(key, (byte) 0);
            throw new IOException("Password rejected or host could not be authenticated");
        }
        return new RemoteLink(socket, key);
    }

    static RemoteLink accept(Socket socket, String password) throws Exception {
        DataInputStream in = new DataInputStream(socket.getInputStream());
        DataOutputStream out = new DataOutputStream(socket.getOutputStream());
        byte[] salt = new byte[16];
        byte[] challenge = new byte[32];
        SecureRandom random = new SecureRandom();
        random.nextBytes(salt);
        random.nextBytes(challenge);
        out.write(MAGIC);
        out.write(salt);
        out.write(challenge);
        out.flush();

        byte[] key = deriveKey(password, salt);
        byte[] clientProof = new byte[32];
        in.readFully(clientProof);
        String challengeHex = hex(challenge);
        byte[] expected = hmac(key, concat(
                "TRG-REMOTE-CLIENT:".getBytes(StandardCharsets.US_ASCII),
                challengeHex.getBytes(StandardCharsets.US_ASCII)));
        if (!MessageDigest.isEqual(clientProof, expected)) {
            Arrays.fill(key, (byte) 0);
            throw new IOException("Password rejected");
        }
        out.write(hmac(key, concat(
                "TRG-REMOTE-SERVER:".getBytes(StandardCharsets.US_ASCII),
                challengeHex.getBytes(StandardCharsets.US_ASCII))));
        out.flush();
        return new RemoteLink(socket, key);
    }

    void sendFrame(byte[] jpeg) throws Exception {
        byte[] payload = new byte[jpeg.length + 1];
        payload[0] = 1;
        System.arraycopy(jpeg, 0, payload, 1, jpeg.length);
        sendPacket(payload);
    }

    // Button values: 1 = left, 2 = right, 3 = middle.
    void sendPointer(int x, int y, int button) throws Exception {
        byte[] payload = new byte[] {
                2, (byte) (x >>> 8), (byte) x, (byte) (y >>> 8), (byte) y, (byte) button
        };
        sendPacket(payload);
    }

    void sendTap(int x, int y) throws Exception {
        sendPointer(x, y, 1);
    }

    void sendScroll(int x, int y, int delta) throws Exception {
        int bounded = Math.max(Short.MIN_VALUE, Math.min(Short.MAX_VALUE, delta));
        byte[] payload = new byte[] {
                3, (byte) (x >>> 8), (byte) x, (byte) (y >>> 8), (byte) y,
                (byte) (bounded >>> 8), (byte) bounded
        };
        sendPacket(payload);
    }

    void sendText(String text) throws Exception {
        byte[] bytes = text.getBytes(StandardCharsets.UTF_8);
        if (bytes.length == 0) return;
        if (bytes.length > MAX_TEXT_BYTES) throw new IOException("Text packet is too large");
        byte[] payload = new byte[bytes.length + 1];
        payload[0] = 4;
        System.arraycopy(bytes, 0, payload, 1, bytes.length);
        sendPacket(payload);
    }

    // 1 = Backspace, 2 = Enter, 3 = Tab, 4 = Escape.
    void sendKey(int key) throws Exception {
        sendPacket(new byte[] { 5, (byte) key });
    }

    private synchronized void sendPacket(byte[] plain) throws Exception {
        byte[] nonce = new byte[12];
        random.nextBytes(nonce);
        Cipher cipher = Cipher.getInstance("AES/GCM/NoPadding");
        cipher.init(Cipher.ENCRYPT_MODE, aesKey, new GCMParameterSpec(128, nonce));
        byte[] encrypted = cipher.doFinal(plain);
        int size = nonce.length + encrypted.length;
        if (size > MAX_PACKET) throw new IOException("Packet too large");
        output.writeInt(size);
        output.write(nonce);
        output.write(encrypted);
        output.flush();
    }

    byte[] readPacket() throws Exception {
        final int size;
        try {
            size = input.readInt();
        } catch (EOFException e) {
            return null;
        }
        if (size < 28 || size > MAX_PACKET) throw new IOException("Invalid packet size");
        byte[] packet = new byte[size];
        input.readFully(packet);
        byte[] nonce = Arrays.copyOfRange(packet, 0, 12);
        byte[] encrypted = Arrays.copyOfRange(packet, 12, packet.length);
        Cipher cipher = Cipher.getInstance("AES/GCM/NoPadding");
        cipher.init(Cipher.DECRYPT_MODE, aesKey, new GCMParameterSpec(128, nonce));
        return cipher.doFinal(encrypted);
    }

    void close() {
        try { socket.close(); } catch (IOException ignored) { }
    }

    private static byte[] deriveKey(String password, byte[] salt) throws Exception {
        byte[] utf8 = password.getBytes(StandardCharsets.UTF_8);
        String hexPassword = hex(utf8);
        PBEKeySpec spec = new PBEKeySpec(hexPassword.toCharArray(), salt, ITERATIONS, 256);
        try {
            return SecretKeyFactory.getInstance("PBKDF2WithHmacSHA256")
                    .generateSecret(spec).getEncoded();
        } finally {
            spec.clearPassword();
            Arrays.fill(utf8, (byte) 0);
        }
    }

    private static byte[] hmac(byte[] key, byte[] message) throws Exception {
        Mac mac = Mac.getInstance("HmacSHA256");
        mac.init(new SecretKeySpec(key, "HmacSHA256"));
        return mac.doFinal(message);
    }

    private static byte[] concat(byte[] a, byte[] b) {
        byte[] result = Arrays.copyOf(a, a.length + b.length);
        System.arraycopy(b, 0, result, a.length, b.length);
        return result;
    }

    private static String hex(byte[] data) {
        StringBuilder builder = new StringBuilder(data.length * 2);
        for (byte value : data) {
            builder.append(String.format(java.util.Locale.ROOT, "%02x", value & 255));
        }
        return builder.toString();
    }
}
