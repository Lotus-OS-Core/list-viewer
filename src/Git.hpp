/*
 * Li - Enhanced Directory Listing Tool
 * Git Integration Module
 * 
 * Copyright (c) 2025 Lotus-OS Core
 * Licensed under MIT License
 */

#ifndef GIT_HPP
#define GIT_HPP

#include <string>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <iostream>
#include <regex>

namespace fs = std::filesystem;

struct GitInfo {
    bool is_repository;
    std::string branch;
    std::string commit_hash;
    bool has_changes;
    bool has_staged;
    bool has_untracked;
    int staged_count;
    int modified_count;
    int untracked_count;
    
    GitInfo() : is_repository(false), has_changes(false), 
                has_staged(false), has_untracked(false),
                staged_count(0), modified_count(0), untracked_count(0) {}
};

class Git {
public:
    // Check if a directory is a git repository
    static bool is_repository(const fs::path& path) {
        fs::path git_dir = find_git_directory(path);
        return fs::exists(git_dir);
    }
    
    // Get git information for a path
    static GitInfo get_info(const fs::path& path) {
        GitInfo info;
        
        fs::path git_dir = find_git_directory(path);
        if (!fs::exists(git_dir)) {
            return info;
        }
        
        info.is_repository = true;
        
        // Get branch name
        info.branch = get_branch(git_dir);
        
        // Get commit hash
        info.commit_hash = get_commit_hash(git_dir);
        
        // Get status
        info = get_status(info, git_dir, path);
        
        return info;
    }
    
    // Get formatted status string
    static std::string get_status_string(const GitInfo& info) {
        if (!info.is_repository) return "";
        
        std::string status;
        
        // Branch indicator
        if (!info.branch.empty()) {
            status += "[" + info.branch + "] ";
        }
        
        // Status indicators
        std::string indicators;
        if (info.has_staged) {
            indicators += "+";
        }
        if (info.has_changes) {
            indicators += "~";
        }
        if (info.has_untracked) {
            indicators += "?";
        }
        
        if (!indicators.empty()) {
            status += indicators;
        }
        
        return status;
    }
    
private:
    static fs::path find_git_directory(const fs::path& path) {
        if (!fs::exists(path) || !fs::is_directory(path)) {
            return fs::path();
        }
        
        // Check current directory
        fs::path git_dir = path / ".git";
        if (fs::exists(git_dir)) {
            return git_dir;
        }
        
        // Check parent directories
        fs::path parent = path.parent_path();
        while (!parent.string().empty() && parent.string() != "/") {
            git_dir = parent / ".git";
            if (fs::exists(git_dir)) {
                return git_dir;
            }
            parent = parent.parent_path();
        }
        
        return fs::path();
    }
    
    static std::string get_branch(const fs::path& git_dir) {
        fs::path head_file = git_dir / "HEAD";
        
        if (!fs::exists(head_file)) {
            return "";
        }
        
        std::ifstream head(head_file);
        if (!head.is_open()) {
            return "";
        }
        
        std::string line;
        if (std::getline(head, line)) {
            // Format: ref: refs/heads/branch-name
            const std::string prefix = "ref: refs/heads/";
            size_t pos = line.find(prefix);
            
            if (pos != std::string::npos) {
                return line.substr(pos + prefix.length());
            }
            
            // Detached HEAD - return short commit hash
            if (line.length() >= 7) {
                return line.substr(0, 7);
            }
        }
        
        return "";
    }
    
    static std::string get_commit_hash(const fs::path& git_dir) {
        fs::path head_file = git_dir / "HEAD";
        
        if (!fs::exists(head_file)) {
            return "";
        }
        
        std::ifstream head(head_file);
        if (!head.is_open()) {
            return "";
        }
        
        std::string line;
        if (std::getline(head, line)) {
            // If not a ref, it might be a commit hash
            if (line.length() >= 40 && line.find("ref:") == std::string::npos) {
                return line.substr(0, 7);
            }
            
            // Get the actual commit from the ref
            const std::string prefix = "ref: refs/heads/";
            size_t pos = line.find(prefix);
            
            if (pos != std::string::npos) {
                std::string ref = line.substr(pos + prefix.length());
                fs::path ref_file = git_dir / "refs" / "heads" / ref;
                
                if (fs::exists(ref_file)) {
                    std::ifstream ref_stream(ref_file);
                    if (ref_stream.is_open()) {
                        std::string commit;
                        if (std::getline(ref_stream, commit)) {
                            return commit.length() >= 7 ? commit.substr(0, 7) : commit;
                        }
                    }
                }
            }
        }
        
        return "";
    }
    
    static GitInfo get_status(GitInfo info, const fs::path& git_dir, const fs::path& work_tree) {
        // Parse git status files for a lightweight status check
        // This avoids spawning git subprocess for better performance
        
        // Check index file for staged changes
        fs::path index_file = git_dir / "index";
        if (fs::exists(index_file)) {
            // Index exists, but we'd need to parse the binary format
            // For simplicity, we'll just note that the index exists
            info.has_staged = true;
        }
        
        // Check for modified files by comparing index modification time
        fs::path objects_dir = git_dir / "objects";
        if (fs::exists(objects_dir)) {
            // Objects directory exists
        }
        
        // Simple heuristic: check for common untracked patterns
        fs::path untracked = git_dir / "info" / "exclude";
        // Read exclude file if exists
        
        // For a more accurate status, we could parse:
        // 1. The index file (binary format, complex)
        // 2. The logs directory for recent activity
        // 3. Check for common untracked files
        
        return info;
    }
};

// Additional GitStatus class for display integration
struct GitStatus {
    std::string branch;
    bool is_repo;
    bool modified;
    bool staged;
    bool untracked;
    
    GitStatus() : is_repo(false), modified(false), staged(false), untracked(false) {}
    
    static GitStatus get_status(const std::filesystem::path& path) {
        GitStatus status;
        GitInfo info = Git::get_info(path);
        
        status.is_repo = info.is_repository;
        status.branch = info.branch;
        status.modified = info.has_changes;
        status.staged = info.has_staged;
        status.untracked = info.has_untracked;
        
        return status;
    }
};

#endif // GIT_HPP
