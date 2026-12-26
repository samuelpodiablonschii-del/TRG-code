package com.trg.studio;

import org.eclipse.jgit.api.Git;
import org.eclipse.jgit.api.Status;
import org.eclipse.jgit.api.errors.GitAPIException;
import org.eclipse.jgit.lib.ObjectId;
import org.eclipse.jgit.lib.Ref;
import org.eclipse.jgit.lib.Repository;
import org.eclipse.jgit.transport.URIish;
import org.eclipse.jgit.revwalk.RevCommit;
import org.eclipse.jgit.transport.UsernamePasswordCredentialsProvider;

import java.io.File;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/** Local Git and GitHub remote operations for a Studio project. */
public final class GitWorkspace {
    private GitWorkspace() {}

    public static boolean isRepository(File directory) {
        return directory != null && new File(directory, ".git").exists();
    }

    public static void initialize(File directory) throws GitAPIException, IOException {
        if (directory == null) throw new IOException("Project directory is missing.");
        if (!directory.exists() && !directory.mkdirs()) throw new IOException("Cannot create project directory.");
        if (!isRepository(directory)) Git.init().setDirectory(directory).call().close();
    }

    public static String status(File directory) throws Exception {
        try (Git git = Git.open(directory)) {
            Status s = git.status().call();
            StringBuilder out = new StringBuilder();
            out.append("Branch: ").append(git.getRepository().getBranch()).append('\n');
            append(out, "Modified", s.getModified());
            append(out, "Added", s.getAdded());
            append(out, "Changed", s.getChanged());
            append(out, "Removed", s.getRemoved());
            append(out, "Missing", s.getMissing());
            append(out, "Untracked", s.getUntracked());
            append(out, "Conflicting", s.getConflicting());
            if (s.isClean()) out.append("Working tree clean\n");
            return out.toString();
        }
    }

    private static void append(StringBuilder out, String label, java.util.Set<String> files) {
        if (files == null || files.isEmpty()) return;
        out.append('\n').append(label).append(":\n");
        for (String file : files) out.append("  ").append(file).append('\n');
    }

    public static void stageAll(File directory) throws Exception {
        try (Git git = Git.open(directory)) {
            git.add().addFilepattern(".").call();
            git.add().setUpdate(true).addFilepattern(".").call();
        }
    }

    public static void commit(File directory, String message, String authorName, String authorEmail) throws Exception {
        if (message == null || message.trim().isEmpty()) throw new IOException("Commit message cannot be empty.");
        try (Git git = Git.open(directory)) {
            git.add().addFilepattern(".").call();
            git.add().setUpdate(true).addFilepattern(".").call();
            git.commit().setMessage(message.trim())
                    .setAuthor(authorName == null || authorName.trim().isEmpty() ? "TRG Studio" : authorName,
                            authorEmail == null || authorEmail.trim().isEmpty() ? "studio@trg.local" : authorEmail)
                    .call();
        }
    }

    public static String history(File directory, int limit) throws Exception {
        try (Git git = Git.open(directory)) {
            StringBuilder out = new StringBuilder();
            Iterable<RevCommit> commits = git.log().setMaxCount(Math.max(1, Math.min(limit, 100))).call();
            for (RevCommit commit : commits) {
                out.append(commit.getName().substring(0, 7)).append("  ")
                   .append(commit.getShortMessage()).append('\n')
                   .append("    ").append(commit.getAuthorIdent().getName()).append(" · ")
                   .append(commit.getAuthorIdent().getWhen()).append("\n");
            }
            return out.length() == 0 ? "No commits yet." : out.toString();
        }
    }

    public static List<String> branches(File directory) throws Exception {
        try (Git git = Git.open(directory)) {
            List<String> result = new ArrayList<>();
            for (Ref ref : git.branchList().call()) result.add(Repository.shortenRefName(ref.getName()));
            Collections.sort(result);
            return result;
        }
    }

    public static void checkout(File directory, String branch) throws Exception {
        try (Git git = Git.open(directory)) { git.checkout().setName(branch).call(); }
    }

    public static void createBranch(File directory, String branch) throws Exception {
        if (branch == null || !branch.matches("[A-Za-z0-9._/-]+") || branch.startsWith("/") || branch.endsWith("/") || branch.contains(".."))
            throw new IOException("Invalid branch name.");
        try (Git git = Git.open(directory)) { git.branchCreate().setName(branch).call(); git.checkout().setName(branch).call(); }
    }

    public static void cloneRepository(String url, File destination, String token) throws Exception {
        if (url == null || !(url.startsWith("https://github.com/") || url.startsWith("https://"))) {
            throw new IOException("Enter a valid HTTPS Git repository URL.");
        }
        if (destination.exists() && destination.list() != null && destination.list().length > 0) {
            throw new IOException("Destination folder must be empty.");
        }
        org.eclipse.jgit.api.CloneCommand command = Git.cloneRepository().setURI(url).setDirectory(destination);
        if (token != null && !token.trim().isEmpty()) {
            command.setCredentialsProvider(new UsernamePasswordCredentialsProvider("x-access-token", token.trim()));
        }
        try (Git ignored = command.call()) { }
    }

    public static void pull(File directory, String token) throws Exception {
        try (Git git = Git.open(directory)) {
            org.eclipse.jgit.api.PullCommand command = git.pull()
                    .setRemote("origin").setRemoteBranchName(git.getRepository().getBranch());
            if (token != null && !token.trim().isEmpty())
                command.setCredentialsProvider(new UsernamePasswordCredentialsProvider("x-access-token", token.trim()));
            org.eclipse.jgit.api.PullResult result = command.call();
            if (!result.isSuccessful()) throw new IOException("Pull did not complete cleanly. Resolve conflicts, then retry.");
        }
    }

    public static void push(File directory, String token) throws Exception {
        try (Git git = Git.open(directory)) {
            org.eclipse.jgit.api.PushCommand command = git.push().setPushAll();
            if (token != null && !token.trim().isEmpty())
                command.setCredentialsProvider(new UsernamePasswordCredentialsProvider("x-access-token", token.trim()));
            Iterable<org.eclipse.jgit.transport.PushResult> results = command.call();
            for (org.eclipse.jgit.transport.PushResult result : results) {
                for (org.eclipse.jgit.transport.RemoteRefUpdate update : result.getRemoteUpdates()) {
                    if (update.getStatus() != org.eclipse.jgit.transport.RemoteRefUpdate.Status.OK
                            && update.getStatus() != org.eclipse.jgit.transport.RemoteRefUpdate.Status.UP_TO_DATE)
                        throw new IOException("Push failed: " + update.getStatus() + " " + update.getMessage());
                }
            }
        }
    }

    public static void setRemote(File directory, String name, String url) throws Exception {
        try (Git git = Git.open(directory)) {
            String remoteName = name == null || name.trim().isEmpty() ? "origin" : name.trim();
            if (url == null || url.trim().isEmpty()) throw new IOException("Remote URL cannot be empty.");
            if (git.getRepository().getConfig().getString("remote", remoteName, "url") == null) {
                git.remoteAdd().setName(remoteName).setUri(new URIish(url.trim())).call();
            } else {
                git.remoteSetUrl().setRemoteName(remoteName)
                        .setRemoteUri(new java.net.URIish(url.trim())).call();
            }
        }
    }

    public static String remote(File directory) throws Exception {
        try (Git git = Git.open(directory)) {
            org.eclipse.jgit.lib.Config config = git.getRepository().getConfig();
            return config.getString("remote", "origin", "url");
        }
    }
}
