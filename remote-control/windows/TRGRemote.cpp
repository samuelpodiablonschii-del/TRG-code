#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <windowsx.h>
#include <bcrypt.h>
#include <gdiplus.h>
#include <objidl.h>
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace Gdiplus;

static constexpr unsigned short kPort = 47821;
static constexpr int kIterations = 250000;
static constexpr DWORD kMaxPacket = 5 * 1024 * 1024;
static const unsigned char kMagic[8] = {'T','R','G','R','C','0','0','1'};

static HWND gWindow, gAddress, gPassword, gStatus, gHostButton, gConnectButton, gStopButton;
static ULONG_PTR gGdiToken = 0;
static std::atomic<bool> gRunning{false};
static std::atomic<bool> gIsViewer{false};
static SOCKET gSocket = INVALID_SOCKET;
static SOCKET gListenSocket = INVALID_SOCKET;
static unsigned char gKey[32]{};
static std::mutex gSendMutex;
static std::mutex gFrameMutex;
static Bitmap* gFrame = nullptr;
static std::wstring gStatusText = L"Not connected";

static void SetStatus(const std::wstring& s) {
    gStatusText = s;
    if (gWindow) PostMessageW(gWindow, WM_APP + 1, 0, 0);
}
static bool SendAll(SOCKET s, const unsigned char* p, int n) {
    while (n > 0) {
        int sent = send(s, reinterpret_cast<const char*>(p), n, 0);
        if (sent <= 0) return false;
        p += sent; n -= sent;
    }
    return true;
}
static bool RecvAll(SOCKET s, unsigned char* p, int n) {
    while (n > 0) {
        int got = recv(s, reinterpret_cast<char*>(p), n, 0);
        if (got <= 0) return false;
        p += got; n -= got;
    }
    return true;
}
static std::string WideToUtf8(const std::wstring& value) {
    if (value.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, value.data(), (int)value.size(), nullptr, 0, nullptr, nullptr);
    std::string result(needed, '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.data(), (int)value.size(), result.data(), needed, nullptr, nullptr);
    return result;
}
static std::string Hex(const unsigned char* data, size_t length) {
    static const char* digits = "0123456789abcdef";
    std::string out; out.reserve(length * 2);
    for (size_t i = 0; i < length; ++i) {
        out.push_back(digits[data[i] >> 4]);
        out.push_back(digits[data[i] & 15]);
    }
    return out;
}
static bool RandomBytes(unsigned char* out, ULONG length) {
    return BCryptGenRandom(nullptr, out, length, BCRYPT_USE_SYSTEM_PREFERRED_RNG) == 0;
}
static bool DeriveKey(const std::wstring& password, const unsigned char salt[16], unsigned char key[32]) {
    std::string utf8 = WideToUtf8(password);
    std::string passwordHex = Hex(reinterpret_cast<const unsigned char*>(utf8.data()), utf8.size());
    BCRYPT_ALG_HANDLE alg = nullptr;
    NTSTATUS status = BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG);
    if (status < 0) return false;
    status = BCryptDeriveKeyPBKDF2(
        alg,
        reinterpret_cast<PUCHAR>(passwordHex.data()), (ULONG)passwordHex.size(),
        const_cast<PUCHAR>(salt), 16,
        kIterations, key, 32, 0);
    BCryptCloseAlgorithmProvider(alg, 0);
    SecureZeroMemory(utf8.data(), utf8.size());
    SecureZeroMemory(passwordHex.data(), passwordHex.size());
    return status >= 0;
}
static bool HmacSha256(const unsigned char key[32], const std::string& message, unsigned char out[32]) {
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    DWORD objectLength = 0, returned = 0;
    std::vector<unsigned char> object;
    NTSTATUS status = BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG);
    if (status < 0) return false;
    status = BCryptGetProperty(alg, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&objectLength), sizeof(objectLength), &returned, 0);
    if (status < 0) { BCryptCloseAlgorithmProvider(alg, 0); return false; }
    object.resize(objectLength);
    status = BCryptCreateHash(alg, &hash, object.data(), objectLength, const_cast<PUCHAR>(key), 32, 0);
    if (status >= 0) status = BCryptHashData(hash, reinterpret_cast<PUCHAR>(const_cast<char*>(message.data())), (ULONG)message.size(), 0);
    if (status >= 0) status = BCryptFinishHash(hash, out, 32, 0);
    if (hash) BCryptDestroyHash(hash);
    BCryptCloseAlgorithmProvider(alg, 0);
    return status >= 0;
}
static bool ConstantEqual(const unsigned char* a, const unsigned char* b, size_t n) {
    unsigned char diff = 0;
    for (size_t i = 0; i < n; ++i) diff |= (unsigned char)(a[i] ^ b[i]);
    return diff == 0;
}
static bool HandshakeClient(SOCKET s, const std::wstring& password) {
    unsigned char header[56];
    if (!RecvAll(s, header, sizeof(header))) return false;
    if (memcmp(header, kMagic, 8) != 0) return false;
    unsigned char key[32], proof[32], expected[32];
    if (!DeriveKey(password, header + 8, key)) return false;
    std::string challenge = Hex(header + 24, 32);
    if (!HmacSha256(key, "TRG-REMOTE-CLIENT:" + challenge, proof) || !SendAll(s, proof, 32)) {
        SecureZeroMemory(key, sizeof(key)); return false;
    }
    if (!RecvAll(s, expected, 32) || !HmacSha256(key, "TRG-REMOTE-SERVER:" + challenge, proof)
        || !ConstantEqual(expected, proof, 32)) {
        SecureZeroMemory(key, sizeof(key)); return false;
    }
    memcpy(gKey, key, 32);
    SecureZeroMemory(key, sizeof(key));
    return true;
}
static bool HandshakeServer(SOCKET s, const std::wstring& password) {
    unsigned char header[56]{};
    memcpy(header, kMagic, 8);
    if (!RandomBytes(header + 8, 16) || !RandomBytes(header + 24, 32) || !SendAll(s, header, sizeof(header)))
        return false;
    unsigned char key[32], received[32], proof[32];
    if (!DeriveKey(password, header + 8, key) || !RecvAll(s, received, 32)) return false;
    std::string challenge = Hex(header + 24, 32);
    bool ok = HmacSha256(key, "TRG-REMOTE-CLIENT:" + challenge, proof) && ConstantEqual(received, proof, 32);
    if (ok) ok = HmacSha256(key, "TRG-REMOTE-SERVER:" + challenge, proof) && SendAll(s, proof, 32);
    if (ok) memcpy(gKey, key, 32);
    SecureZeroMemory(key, sizeof(key));
    return ok;
}
static bool AesGcmEncrypt(const unsigned char* plain, ULONG length, std::vector<unsigned char>& envelope) {
    BCRYPT_ALG_HANDLE alg = nullptr; BCRYPT_KEY_HANDLE keyHandle = nullptr;
    DWORD objectLength = 0, returned = 0;
    std::vector<unsigned char> object;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_AES_ALGORITHM, nullptr, 0) < 0) return false;
    if (BCryptSetProperty(alg, BCRYPT_CHAINING_MODE, (PUCHAR)BCRYPT_CHAIN_MODE_GCM,
        sizeof(BCRYPT_CHAIN_MODE_GCM), 0) < 0) { BCryptCloseAlgorithmProvider(alg,0); return false; }
    if (BCryptGetProperty(alg, BCRYPT_OBJECT_LENGTH, (PUCHAR)&objectLength, sizeof(objectLength), &returned, 0) < 0) {
        BCryptCloseAlgorithmProvider(alg,0); return false;
    }
    object.resize(objectLength);
    if (BCryptGenerateSymmetricKey(alg, &keyHandle, object.data(), objectLength, gKey, 32, 0) < 0) {
        BCryptCloseAlgorithmProvider(alg,0); return false;
    }
    unsigned char nonce[12], tag[16];
    if (!RandomBytes(nonce, sizeof(nonce))) { BCryptDestroyKey(keyHandle); BCryptCloseAlgorithmProvider(alg,0); return false; }
    std::vector<unsigned char> cipher(length);
    BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO auth;
    BCRYPT_INIT_AUTH_MODE_INFO(auth);
    auth.pbNonce = nonce; auth.cbNonce = sizeof(nonce);
    auth.pbTag = tag; auth.cbTag = sizeof(tag);
    ULONG written = 0;
    NTSTATUS status = BCryptEncrypt(keyHandle, const_cast<PUCHAR>(plain), length, &auth, nullptr, 0,
        cipher.data(), (ULONG)cipher.size(), &written, 0);
    if (status >= 0) {
        envelope.clear(); envelope.reserve(12 + written + 16);
        envelope.insert(envelope.end(), nonce, nonce + 12);
        envelope.insert(envelope.end(), cipher.begin(), cipher.begin() + written);
        envelope.insert(envelope.end(), tag, tag + 16);
    }
    BCryptDestroyKey(keyHandle); BCryptCloseAlgorithmProvider(alg,0);
    return status >= 0;
}
static bool AesGcmDecrypt(const unsigned char* envelope, ULONG length, std::vector<unsigned char>& plain) {
    if (length < 28) return false;
    BCRYPT_ALG_HANDLE alg = nullptr; BCRYPT_KEY_HANDLE keyHandle = nullptr;
    DWORD objectLength = 0, returned = 0;
    std::vector<unsigned char> object;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_AES_ALGORITHM, nullptr, 0) < 0) return false;
    if (BCryptSetProperty(alg, BCRYPT_CHAINING_MODE, (PUCHAR)BCRYPT_CHAIN_MODE_GCM,
        sizeof(BCRYPT_CHAIN_MODE_GCM), 0) < 0) { BCryptCloseAlgorithmProvider(alg,0); return false; }
    if (BCryptGetProperty(alg, BCRYPT_OBJECT_LENGTH, (PUCHAR)&objectLength, sizeof(objectLength), &returned, 0) < 0) {
        BCryptCloseAlgorithmProvider(alg,0); return false;
    }
    object.resize(objectLength);
    if (BCryptGenerateSymmetricKey(alg, &keyHandle, object.data(), objectLength, gKey, 32, 0) < 0) {
        BCryptCloseAlgorithmProvider(alg,0); return false;
    }
    const ULONG cipherLength = length - 28;
    std::vector<unsigned char> result(cipherLength);
    BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO auth;
    BCRYPT_INIT_AUTH_MODE_INFO(auth);
    auth.pbNonce = const_cast<PUCHAR>(envelope); auth.cbNonce = 12;
    auth.pbTag = const_cast<PUCHAR>(envelope + 12 + cipherLength); auth.cbTag = 16;
    ULONG written = 0;
    NTSTATUS status = BCryptDecrypt(keyHandle, const_cast<PUCHAR>(envelope + 12), cipherLength,
        &auth, nullptr, 0, result.data(), (ULONG)result.size(), &written, 0);
    if (status >= 0) { result.resize(written); plain.swap(result); }
    BCryptDestroyKey(keyHandle); BCryptCloseAlgorithmProvider(alg,0);
    return status >= 0;
}
static bool SendPacket(const unsigned char* plain, ULONG length) {
    std::lock_guard<std::mutex> guard(gSendMutex);
    if (gSocket == INVALID_SOCKET) return false;
    std::vector<unsigned char> envelope;
    if (!AesGcmEncrypt(plain, length, envelope)) return false;
    uint32_t size = htonl((uint32_t)envelope.size());
    return SendAll(gSocket, (unsigned char*)&size, 4)
        && SendAll(gSocket, envelope.data(), (int)envelope.size());
}
static bool ReadPacket(SOCKET s, std::vector<unsigned char>& plain) {
    uint32_t netSize = 0;
    if (!RecvAll(s, (unsigned char*)&netSize, 4)) return false;
    uint32_t size = ntohl(netSize);
    if (size < 28 || size > kMaxPacket) return false;
    std::vector<unsigned char> envelope(size);
    return RecvAll(s, envelope.data(), (int)size) && AesGcmDecrypt(envelope.data(), size, plain);
}
static bool GetJpegEncoder(CLSID* clsid) {
    UINT count = 0, bytes = 0;
    GetImageEncodersSize(&count, &bytes);
    if (!bytes) return false;
    std::vector<unsigned char> storage(bytes);
    auto codecs = reinterpret_cast<ImageCodecInfo*>(storage.data());
    if (GetImageEncoders(count, bytes, codecs) != Ok) return false;
    for (UINT i = 0; i < count; ++i) {
        if (wcscmp(codecs[i].MimeType, L"image/jpeg") == 0) { *clsid = codecs[i].Clsid; return true; }
    }
    return false;
}
static std::vector<unsigned char> CaptureJpeg() {
    int width = GetSystemMetrics(SM_CXSCREEN), height = GetSystemMetrics(SM_CYSCREEN);
    if (width <= 0 || height <= 0) return {};
    HDC screen = GetDC(nullptr);
    if (!screen) return {};
    HDC memoryDc = CreateCompatibleDC(screen);
    HBITMAP capture = CreateCompatibleBitmap(screen, width, height);
    if (!memoryDc || !capture) {
        if (capture) DeleteObject(capture);
        if (memoryDc) DeleteDC(memoryDc);
        ReleaseDC(nullptr, screen);
        return {};
    }
    HGDIOBJ previous = SelectObject(memoryDc, capture);
    BOOL copied = BitBlt(memoryDc, 0, 0, width, height, screen, 0, 0, SRCCOPY | CAPTUREBLT);
    SelectObject(memoryDc, previous);
    ReleaseDC(nullptr, screen);
    if (!copied) {
        DeleteObject(capture); DeleteDC(memoryDc); return {};
    }
    std::unique_ptr<Bitmap> bitmap(new Bitmap(capture, nullptr));
    CLSID encoder;
    if (!GetJpegEncoder(&encoder)) {
        bitmap.reset(); DeleteObject(capture); DeleteDC(memoryDc); return {};
    }
    IStream* stream = nullptr;
    if (CreateStreamOnHGlobal(nullptr, TRUE, &stream) != S_OK) {
        bitmap.reset(); DeleteObject(capture); DeleteDC(memoryDc); return {};
    }
    EncoderParameters params{};
    ULONG quality = 42;
    params.Count = 1;
    params.Parameter[0].Guid = EncoderQuality;
    params.Parameter[0].Type = EncoderParameterValueTypeLong;
    params.Parameter[0].NumberOfValues = 1;
    params.Parameter[0].Value = &quality;
    if (bitmap->Save(stream, &encoder, &params) != Ok) {
        stream->Release(); bitmap.reset(); DeleteObject(capture); DeleteDC(memoryDc); return {};
    }
    STATSTG stat{};
    stream->Stat(&stat, STATFLAG_NONAME);
    SIZE_T length = (SIZE_T)stat.cbSize.QuadPart;
    HGLOBAL memory = nullptr;
    GetHGlobalFromStream(stream, &memory);
    auto data = static_cast<unsigned char*>(GlobalLock(memory));
    std::vector<unsigned char> bytes;
    if (data && length > 0 && length <= kMaxPacket - 64) bytes.assign(data, data + length);
    if (data) GlobalUnlock(memory);
    stream->Release();
    bitmap.reset();
    DeleteObject(capture);
    DeleteDC(memoryDc);
    return bytes;
}
static void UpdateFrame(const unsigned char* bytes, size_t length) {
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, length);
    if (!memory) return;
    void* target = GlobalLock(memory);
    memcpy(target, bytes, length);
    GlobalUnlock(memory);
    IStream* stream = nullptr;
    if (CreateStreamOnHGlobal(memory, TRUE, &stream) != S_OK) { GlobalFree(memory); return; }
    Bitmap decoded(stream);
    Bitmap* copy = decoded.Clone(0, 0, decoded.GetWidth(), decoded.GetHeight(), PixelFormat32bppARGB);
    stream->Release();
    if (!copy || copy->GetLastStatus() != Ok) { delete copy; return; }
    {
        std::lock_guard<std::mutex> guard(gFrameMutex);
        delete gFrame;
        gFrame = copy;
    }
    if (gWindow) InvalidateRect(gWindow, nullptr, FALSE);
}
static void ApplyPointer(unsigned short x, unsigned short y, unsigned char button) {
    DWORD down = MOUSEEVENTF_LEFTDOWN, up = MOUSEEVENTF_LEFTUP;
    if (button == 2) { down = MOUSEEVENTF_RIGHTDOWN; up = MOUSEEVENTF_RIGHTUP; }
    else if (button == 3) { down = MOUSEEVENTF_MIDDLEDOWN; up = MOUSEEVENTF_MIDDLEUP; }
    INPUT input[3]{};
    input[0].type = INPUT_MOUSE;
    input[0].mi.dx = x;
    input[0].mi.dy = y;
    input[0].mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
    input[1].type = INPUT_MOUSE;
    input[1].mi.dwFlags = down;
    input[2].type = INPUT_MOUSE;
    input[2].mi.dwFlags = up;
    SendInput(3, input, sizeof(INPUT));
}
static void ApplyWheel(unsigned short x, unsigned short y, short delta) {
    INPUT input[2]{};
    input[0].type = INPUT_MOUSE;
    input[0].mi.dx = x;
    input[0].mi.dy = y;
    input[0].mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
    input[1].type = INPUT_MOUSE;
    input[1].mi.mouseData = (DWORD)(LONG)delta;
    input[1].mi.dwFlags = MOUSEEVENTF_WHEEL;
    SendInput(2, input, sizeof(INPUT));
}
static void SendUnicodeText(const unsigned char* utf8, size_t length) {
    if (!utf8 || length == 0 || length > 4096) return;
    int required = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
        reinterpret_cast<LPCCH>(utf8), (int)length, nullptr, 0);
    if (required <= 0 || required > 4096) return;
    std::wstring text(required, L'\0');
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
        reinterpret_cast<LPCCH>(utf8), (int)length, text.data(), required) != required) return;
    std::vector<INPUT> events;
    events.reserve(text.size() * 2);
    for (wchar_t character : text) {
        INPUT down{};
        down.type = INPUT_KEYBOARD;
        down.ki.wScan = (WORD)character;
        down.ki.dwFlags = KEYEVENTF_UNICODE;
        events.push_back(down);
        INPUT up = down;
        up.ki.dwFlags |= KEYEVENTF_KEYUP;
        events.push_back(up);
    }
    for (size_t offset = 0; offset < events.size();) {
        UINT amount = (UINT)std::min<size_t>(events.size() - offset, 512);
        SendInput(amount, events.data() + offset, sizeof(INPUT));
        offset += amount;
    }
}
static void SendRemoteKey(unsigned char code) {
    WORD key = 0;
    switch (code) {
        case 1: key = VK_BACK; break;
        case 2: key = VK_RETURN; break;
        case 3: key = VK_TAB; break;
        case 4: key = VK_ESCAPE; break;
        case 5: key = VK_LEFT; break;
        case 6: key = VK_RIGHT; break;
        case 7: key = VK_UP; break;
        case 8: key = VK_DOWN; break;
        default: return;
    }
    INPUT input[2]{};
    input[0].type = INPUT_KEYBOARD;
    input[0].ki.wVk = key;
    input[1] = input[0];
    input[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, input, sizeof(INPUT));
}
static void ReaderLoop(SOCKET s) {
    while (gRunning.load()) {
        std::vector<unsigned char> packet;
        if (!ReadPacket(s, packet) || packet.empty()) break;
        if (packet[0] == 2 && (packet.size() == 5 || packet.size() == 6)) {
            unsigned short x = (unsigned short)((packet[1] << 8) | packet[2]);
            unsigned short y = (unsigned short)((packet[3] << 8) | packet[4]);
            unsigned char button = packet.size() == 6 ? packet[5] : 1;
            if (button >= 1 && button <= 3) ApplyPointer(x, y, button);
        } else if (packet[0] == 3 && packet.size() == 7) {
            unsigned short x = (unsigned short)((packet[1] << 8) | packet[2]);
            unsigned short y = (unsigned short)((packet[3] << 8) | packet[4]);
            short delta = (short)(((unsigned short)packet[5] << 8) | packet[6]);
            ApplyWheel(x, y, delta);
        } else if (packet[0] == 4 && packet.size() > 1 && packet.size() <= 4097) {
            SendUnicodeText(packet.data() + 1, packet.size() - 1);
        } else if (packet[0] == 5 && packet.size() == 2) {
            SendRemoteKey(packet[1]);
        }
    }
    gRunning = false;
    SetStatus(L"Peer disconnected.");
}
static std::wstring ReadEdit(HWND edit) {
    int length = GetWindowTextLengthW(edit);
    std::wstring value(length + 1, L'\0');
    GetWindowTextW(edit, value.data(), length + 1);
    value.resize(length);
    return value;
}
static void HostWorker(std::wstring password) {
    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) { SetStatus(L"WSAStartup failed."); return; }
    SOCKET listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listener == INVALID_SOCKET) { WSACleanup(); SetStatus(L"Could not create listener."); return; }
    gListenSocket = listener;
    BOOL reuse = TRUE; setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, (char*)&reuse, sizeof(reuse));
    sockaddr_in address{}; address.sin_family = AF_INET; address.sin_port = htons(kPort); address.sin_addr.s_addr = INADDR_ANY;
    if (bind(listener, (sockaddr*)&address, sizeof(address)) != 0 || listen(listener, 1) != 0) {
        closesocket(listener); gListenSocket = INVALID_SOCKET; WSACleanup();
        SetStatus(L"Could not listen on TCP port 47821."); return;
    }
    SetStatus(L"Waiting for a connection on port 47821...");
    while (gRunning.load()) {
        sockaddr_in peer{}; int size = sizeof(peer);
        SOCKET client = accept(listener, (sockaddr*)&peer, &size);
        if (client == INVALID_SOCKET) break;
        if (!HandshakeServer(client, password)) { closesocket(client); continue; }
        wchar_t ip[64]{}; InetNtopW(AF_INET, &peer.sin_addr, ip, 64);
        std::wstring question = L"Allow this device to view and control this PC?\n\nPeer: ";
        question += ip;
        question += L"\n\nSelect No to reject the connection.";
        if (!gRunning.load()
            || MessageBoxW(gWindow, question.c_str(), L"TRG Remote connection request", MB_YESNO | MB_ICONQUESTION) != IDYES) {
            closesocket(client); continue;
        }
        gSocket = client;
        gIsViewer = false;
        SetStatus(L"Sharing this PC. Close the app or press Stop to disconnect.");
        std::thread reader(ReaderLoop, client);
        reader.detach();
        while (gRunning.load()) {
            auto jpeg = CaptureJpeg();
            if (!jpeg.empty()) {
                std::vector<unsigned char> packet(jpeg.size() + 1);
                packet[0] = 1; memcpy(packet.data() + 1, jpeg.data(), jpeg.size());
                if (!SendPacket(packet.data(), (ULONG)packet.size())) break;
            }
            Sleep(140);
        }
        if (gSocket != INVALID_SOCKET) { shutdown(gSocket, SD_BOTH); closesocket(gSocket); gSocket = INVALID_SOCKET; }
        gRunning = false;
    }
    if (gListenSocket == listener) {
        closesocket(listener);
        gListenSocket = INVALID_SOCKET;
    }
    WSACleanup();
}
static void ClientWorker(std::wstring host, std::wstring password) {
    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) { SetStatus(L"WSAStartup failed."); return; }
    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) { WSACleanup(); SetStatus(L"Could not create socket."); return; }
    sockaddr_in address{}; address.sin_family = AF_INET; address.sin_port = htons(kPort);
    std::string hostUtf8 = WideToUtf8(host);
    if (InetPtonA(AF_INET, hostUtf8.c_str(), &address.sin_addr) != 1
        || connect(s, (sockaddr*)&address, sizeof(address)) != 0) {
        closesocket(s); WSACleanup(); SetStatus(L"Connect failed. Check the IP and private-network firewall rule."); return;
    }
    if (!HandshakeClient(s, password)) {
        closesocket(s); WSACleanup(); SetStatus(L"Authentication failed. Check the shared secret."); return;
    }
    gSocket = s; gIsViewer = true;
    SetStatus(L"Connected. Click the remote screen below to send a tap.");
    while (gRunning.load()) {
        std::vector<unsigned char> packet;
        if (!ReadPacket(s, packet)) break;
        if (packet.size() > 1 && packet[0] == 1) UpdateFrame(packet.data() + 1, packet.size() - 1);
    }
    if (gSocket == s) gSocket = INVALID_SOCKET;
    closesocket(s); WSACleanup();
    gRunning = false;
    SetStatus(L"Disconnected.");
}
static void StartHost() {
    if (gRunning.exchange(true)) return;
    std::wstring password = ReadEdit(gPassword);
    if (password.size() < 16) { gRunning = false; SetStatus(L"Use a unique shared secret with at least 16 characters."); return; }
    std::thread(HostWorker, password).detach();
}
static void StartClient() {
    if (gRunning.exchange(true)) return;
    std::wstring host = ReadEdit(gAddress), password = ReadEdit(gPassword);
    if (host.empty() || password.size() < 16) {
        gRunning = false; SetStatus(L"Enter an IP address and a unique secret of at least 16 characters."); return;
    }
    std::thread(ClientWorker, host, password).detach();
}
static void StopConnection() {
    gRunning = false;
    if (gSocket != INVALID_SOCKET) {
        shutdown(gSocket, SD_BOTH);
    }
    if (gListenSocket != INVALID_SOCKET) {
        closesocket(gListenSocket);
        gListenSocket = INVALID_SOCKET;
    }
    gIsViewer = false;
    SetStatus(L"Stopped.");
}
static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE: {
        gWindow = hwnd;
        CreateWindowW(L"STATIC", L"TRG REMOTE", WS_CHILD | WS_VISIBLE, 18, 12, 180, 28, hwnd, nullptr, nullptr, nullptr);
        CreateWindowW(L"STATIC", L"Computer IP", WS_CHILD | WS_VISIBLE, 18, 48, 85, 22, hwnd, nullptr, nullptr, nullptr);
        gAddress = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"192.168.1.1", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 105, 45, 170, 25, hwnd, (HMENU)1001, nullptr, nullptr);
        CreateWindowW(L"STATIC", L"Shared secret", WS_CHILD | WS_VISIBLE, 290, 48, 90, 22, hwnd, nullptr, nullptr, nullptr);
        gPassword = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_PASSWORD | ES_AUTOHSCROLL, 385, 45, 230, 25, hwnd, (HMENU)1002, nullptr, nullptr);
        gHostButton = CreateWindowW(L"BUTTON", L"Host PC", WS_CHILD | WS_VISIBLE, 18, 82, 110, 30, hwnd, (HMENU)1003, nullptr, nullptr);
        gConnectButton = CreateWindowW(L"BUTTON", L"Connect to phone", WS_CHILD | WS_VISIBLE, 138, 82, 145, 30, hwnd, (HMENU)1004, nullptr, nullptr);
        gStopButton = CreateWindowW(L"BUTTON", L"Stop", WS_CHILD | WS_VISIBLE, 293, 82, 80, 30, hwnd, (HMENU)1005, nullptr, nullptr);
        gStatus = CreateWindowW(L"STATIC", L"Not connected", WS_CHILD | WS_VISIBLE, 385, 86, 460, 24, hwnd, nullptr, nullptr, nullptr);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == 1003) StartHost();
        else if (LOWORD(wParam) == 1004) StartClient();
        else if (LOWORD(wParam) == 1005) StopConnection();
        return 0;
    case WM_APP + 1:
        if (gStatus) SetWindowTextW(gStatus, gStatusText.c_str());
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    case WM_LBUTTONUP:
        if (gIsViewer.load() && gSocket != INVALID_SOCKET && GET_Y_LPARAM(lParam) >= 120) {
            int x = GET_X_LPARAM(lParam), y = GET_Y_LPARAM(lParam);
            RECT rect{}; GetClientRect(hwnd, &rect);
            int width = std::max(1, (int)rect.right);
            int top = 120, usableH = std::max(1, (int)rect.bottom - top);
            unsigned short nx = (unsigned short)(std::clamp(x, 0, width - 1) * 65535 / width);
            unsigned short ny = (unsigned short)(std::clamp(y - top, 0, usableH - 1) * 65535 / usableH);
            unsigned char tap[6] = {2, (unsigned char)(nx >> 8), (unsigned char)nx,
                (unsigned char)(ny >> 8), (unsigned char)ny, 1};
            SendPacket(tap, sizeof(tap));
        }
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC dc = BeginPaint(hwnd, &ps);
        Graphics graphics(dc);
        RECT rect{}; GetClientRect(hwnd, &rect);
        SolidBrush background(Color(255, 7, 9, 14));
        graphics.FillRectangle(&background, 0, 120, rect.right, std::max(1, rect.bottom - 120));
        std::lock_guard<std::mutex> guard(gFrameMutex);
        if (gFrame) graphics.DrawImage(gFrame, 0, 120, rect.right, std::max(1, rect.bottom - 120));
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        StopConnection();
        { std::lock_guard<std::mutex> guard(gFrameMutex); delete gFrame; gFrame = nullptr; }
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    GdiplusStartupInput gsi;
    if (GdiplusStartup(&gGdiToken, &gsi, nullptr) != Ok) return 1;
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc; wc.hInstance = instance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"TRGRemoteWindow";
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowW(wc.lpszClassName, L"TRG Remote", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 880, 660, nullptr, nullptr, instance, nullptr);
    if (!hwnd) { GdiplusShutdown(gGdiToken); return 1; }
    ShowWindow(hwnd, show); UpdateWindow(hwnd);
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    GdiplusShutdown(gGdiToken);
    return (int)msg.wParam;
}
