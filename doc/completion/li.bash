#!/bin/bash
# Bash completion for li
# Enhanced directory listing tool
#
# Copyright (c) 2025 Lotus-OS Core
# Licensed under MIT License

_li_completion() {
    local cur prev words cword
    _init_completion || return

    # Global options
    local opts="-h --help -v --version -c --config -a --all -A --almost-all
                -l -1 -g -o -C -x -n --table -N --two-column -T --table-meta
                -k --tree -K -z -Z -R --recursive -d --dirs-first
                --group-directories-first -F --classify -f
                -q --hide-control-chars -Q --quote-name -b --escape -P --show-control-chars
                -i --inode -D --dired -H --human-readable --si
                --git --no-git --stats --no-icons
                --icons --color --color-dirs --color-files
                --time-style --block-size --quoting-style
                --indicator-style --format --width --sort
                --reverse --hyperlink"

    # File extensions for completion
    local exts="*.cpp *.hpp *.h *.c *.py *.js *.ts *.html *.css *.json
                *.xml *.yaml *.yml *.md *.txt *.pdf *.zip *.tar *.gz
                *.jpg *.jpeg *.png *.gif *.mp3 *.wav *.mp4 *.avi"

    # Directory completion
    if [[ "$cur" == *:* ]]; then
        # Handle remote paths (SSH, etc.)
        _comp_path_files -d
        return
    fi

    # Option completion
    if [[ "$cur" == -* ]]; then
        COMPREPLY=($(compgen -W "$opts" -- "$cur"))
        return
    fi

    # Argument completion
    case "$prev" in
        -c|--config)
            _comp_path_files -f
            return
            ;;
        --icons|--color)
            COMPREPLY=($(compgen -W "always auto never" -- "$cur"))
            return
            ;;
        --color-dirs|--color-files)
            COMPREPLY=($(compgen -W "blue green red yellow cyan magenta
                                        white black bright-blue bright-green
                                        bright-red bright-yellow bright-cyan
                                        bright-magenta bright-white" -- "$cur"))
            return
            ;;
        --time-style)
            COMPREPLY=($(compgen -W "full-iso long-iso iso relative" -- "$cur"))
            return
            ;;
        --block-size)
            COMPREPLY=($(compgen -W "1K 1M 1G 1T 1P" -- "$cur"))
            return
            ;;
        --quoting-style)
            COMPREPLY=($(compgen -W "literal shell shell-always shell-escape
                                        escape locale clocale" -- "$cur"))
            return
            ;;
        --indicator-style)
            COMPREPLY=($(compgen -W "none slash file-type classify" -- "$cur"))
            return
            ;;
        --format)
            COMPREPLY=($(compgen -W "across commas horizontal long single-column
                                        verbose vertical" -- "$cur"))
            return
            ;;
        --sort)
            COMPREPLY=($(compgen -W "name size time extension type" -- "$cur"))
            return
            ;;
        --width)
            return
            ;;
        --hyperlink)
            COMPREPLY=($(compgen -W "always auto never" -- "$cur"))
            return
            ;;
        *)
            # Default: complete files and directories
            _comp_path_files -d
            return
            ;;
    esac
}

# Register the completion function
complete -F _li_completion li

# Alias for convenience
complete -F _li_completion ls 2>/dev/null || true
