/*
 * Li - Enhanced Directory Listing Tool
 * Main Entry Point
 * 
 * Copyright (c) 2025 Lotus-OS Core
 * Licensed under MIT License
 */

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <algorithm>
#include <cstring>
#include <cstdlib>
#include <fstream>

#include "Args.hpp"
#include "FileSystem.hpp"
#include "Display.hpp"
#include "Theme.hpp"
#include "Utils.hpp"
#include "Git.hpp"
#include "Config.hpp"

namespace fs = std::filesystem;

// Global theme engine
ThemeEngine g_theme;

// Print version information
void print_version() {
    std::cout << "li (List Interactive) v2.0.0\n";
    std::cout << "Enhanced directory listing tool\n";
    std::cout << "Built with C++20 and std::filesystem\n\n";
    std::cout << "Copyright (c) 2025 Lotus-OS Core\n";
    std::cout << "MIT License - See LICENSE for details\n";
}

// Print help information
void print_help(const std::string& program_name) {
    std::cout << "Usage: " << program_name << " [OPTIONS] [PATH]\n\n";
    
    std::cout << "A modern, feature-rich replacement for ls with colors, icons, and\n";
    std::cout << "advanced display modes. Lists directory contents in a beautiful,\n";
    std::cout << "informative format.\n\n";
    
    std::cout << "OPTIONS:\n";
    std::cout << "  --help                  Show this help message\n";
    std::cout << "  -v, --version           Show version information\n";
    std::cout << "  -c, --config <file>     Use custom configuration file\n";
    std::cout << "  -a, --all               Show hidden files (dotfiles)\n";
    std::cout << "  -A, --almost-all        Show hidden files except . and ..\n";
    std::cout << "  -l, --long              Use long listing format\n";
    std::cout << "  -1                      One file per line\n";
    std::cout << "  -g                      Like -l, but omit owner\n";
    std::cout << "  -o                      Like -l, but omit group\n";
    std::cout << "  -C                      List in columns (default)\n";
    std::cout << "  -x                      List entries by lines instead of by columns\n";
    std::cout << "  -t                      Sort by modification time (newest first)\n";
    std::cout << "  -s, --sort=SORT         Sort by: name, size, time, extension, type\n";
    std::cout << "  -S                      Sort by file size (largest first)\n";
    std::cout << "  -X                      Sort by extension\n";
    std::cout << "  -r, --reverse           Reverse sort order\n";
    std::cout << "  -R, --recursive         Recursively list directories\n";
    std::cout << "  -k, --tree              Display as tree structure\n";
    std::cout << "  -K                      Tree view with file sizes\n";
    std::cout << "  -z, --zebra             Zebra striped long listing\n";
    std::cout << "  -Z                      Zebra with metadata\n";
    std::cout << "  -n, --table             Table format with name and size\n";
    std::cout << "  -N, --two-column        Compact two-column format\n";
    std::cout << "  -T, --table-meta        Table with metadata\n";
    std::cout << "  -d, --dirs-first        List directories before files\n";
    std::cout << "  -F, --classify          Append indicator (one of */=>@|) to entries\n";
    std::cout << "  --group-directories-first  Same as --dirs-first\n";
    std::cout << "  --time-style=STYLE      Time format: full-iso, long-iso, iso, relative\n";
    std::cout << "  -h, -H, --human-readable Print sizes in human readable format (K, M, G)\n";
    std::cout << "  --si                    Like -H but use 1000 instead of 1024\n";
    std::cout << "  -i, --inode             Print inode number\n";
    std::cout << "  -p, --indicator-style=STYLE  Add /=@| to directories\n";
    std::cout << "  --no-icons              Disable file type icons\n";
    std::cout << "  --icons=WHEN            When to show icons: always, auto, never\n";
    std::cout << "  --color=WHEN            When to colorize: always, auto, never\n";
    std::cout << "  --color-dirs=COLOR      Color for directories\n";
    std::cout << "  --color-files=COLOR     Color for regular files\n";
    std::cout << "  --git                   Show git status\n";
    std::cout << "  --no-git                Disable git integration\n";
    std::cout << "  --stats                 Show summary statistics\n";
    std::cout << "  -f                      Do not sort, enable -a, disable -l\n";
    std::cout << "  -q, --hide-control-chars  Hide non-printable characters\n";
    std::cout << "  -Q, --quote-name        Enclose entry names in double quotes\n";
    std::cout << "  --block-size=SIZE       Block size for sizes (e.g., 1K, 1M)\n";
    std::cout << "  -D, --dired             Generate output for Emacs dired mode\n";
    std::cout << "  --quoting-style=STYLE   Quoting style: literal, shell, shell-always,\n";
    std::cout << "                          shell-escape, escape, locale, clocale\n";
    std::cout << "  -b, --escape            Print C-style escapes for non-printable chars\n";
    std::cout << "  --width=COLS            Set output width\n";
    std::cout << "  -P, --show-control-chars  Show non-printable characters\n";
    std::cout << "  --file-type             Like -F but don't add *\n";
    std::cout << "  --hyperlink=WHEN        Show hyperlinks: always, auto, never\n";
    std::cout << "  --format=WORD           Across (-x), commas (-m), horizontal (-x),\n";
    std::cout << "                          long (-l), single-column (-1), verbose (-l),\n";
    std::cout << "                          vertical (-C)\n";
    
    std::cout << "\nEXAMPLES:\n";
    std::cout << "  li                      List current directory\n";
    std::cout << "  li /usr/bin             List /usr/bin\n";
    std::cout << "  li -l                   Long format listing\n";
    std::cout << "  li -lh                  Long format with human readable sizes\n";
    std::cout << "  li -R                   Recursive listing\n";
    std::cout << "  li -k /usr              Tree view of /usr\n";
    std::cout << "  li -z                   Zebra striped listing\n";
    std::cout << "  li --git                Show git status\n";
    std::cout << "  li --sort=size          Sort by size\n";
    std::cout << "  li --sort=time          Sort by modification time\n";
    
    std::cout << "\nEXIT STATUS:\n";
    std::cout << "  0   Success\n";
    std::cout << "  1   Minor errors (e.g., cannot access directory)\n";
    std::cout << "  2   Serious errors (e.g., cannot read command line options)\n";
    
    std::cout << "\nFor full documentation, see man li\n";
}

int main(int argc, char* argv[]) {
    // Parse command line arguments
    Args args;
    if (!args.parse(argc, argv)) {
        std::cerr << "Try 'li --help' for more information.\n";
        return 2;
    }
    
    // Handle help and version flags
    if (args.show_help) {
        print_help(argv[0]);
        return 0;
    }
    
    if (args.show_version) {
        print_version();
        return 0;
    }
    
    // Load configuration if specified
    Config config;
    if (!args.config_file.empty()) {
        if (!config.load(args.config_file)) {
            std::cerr << "Warning: Could not load config file: " << args.config_file << "\n";
        }
    } else {
        // Try to load default config
        config.load_default();
    }
    
    // Apply configuration defaults for unset options
    args.apply_config(config);
    
    // Initialize theme engine
    g_theme.set_color_mode(static_cast<int>(args.color_mode));
    g_theme.set_icons_mode(static_cast<int>(args.icons_mode));
    g_theme.set_theme(config.theme);
    
    // Get terminal width if needed
    int terminal_width = Utils::get_terminal_width();
    if (args.width > 0) {
        terminal_width = args.width;
    }
    
    // Set display width
    Display::set_terminal_width(terminal_width);
    
    try {
        // Determine target path
        fs::path target_path = args.paths.empty() ? fs::current_path() : fs::path(args.paths[0]);
        
        // Scan filesystem
        FileSystemScanner scanner(args);
        std::vector<FileInfo> files;
        
        if (!scanner.scan(target_path, files)) {
            std::cerr << "li: cannot access '" << target_path << "': "
                      << scanner.get_last_error() << "\n";
            return 1;
        }
        
        // Apply sorting
        scanner.sort_files(files);
        
        // Git integration
        GitStatus git_status;
        if (args.enable_git) {
            git_status = GitStatus::get_status(target_path);
        }
        
        // Display results
        Display display(args, terminal_width);
        
        if (args.tree_mode) {
            display.render_tree(files, target_path, git_status);
        } else if (args.zebra_mode) {
            display.render_zebra(files, git_status);
        } else if (args.table_mode) {
            display.render_table(files, git_status);
        } else if (args.two_column_mode) {
            display.render_two_column(files);
        } else if (args.long_format) {
            display.render_long(files, git_status);
        } else {
            display.render_grid(files);
        }
        
        // Show statistics if requested
        if (args.show_stats) {
            display.render_stats(files);
        }
        
        return 0;
        
    } catch (const fs::filesystem_error& e) {
        std::cerr << "li: " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "li: error: " << e.what() << "\n";
        return 1;
    }
}
