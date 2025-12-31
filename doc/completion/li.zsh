#compdef li
# Zsh completion for li
# Enhanced directory listing tool
#
# Copyright (c) 2025 Lotus-OS Core
# Licensed under MIT License

_li() {
    local -a opts
    
    opts=(
        '(-h --help)'{-h,--help}'[Display help message]'
        '(-v --version)'{-v,--version}'[Display version information]'
        '(-c --config)'{-c,--config}'[Use custom configuration file]:config file:_files'
        '(-a --all)'{-a,--all}'[Do not ignore entries starting with .]'
        '(-A --almost-all)'{-A,--almost-all}'[Do not list implied . and ..]'
        '(-l)'{-l}'[Use a long listing format]'
        '(-1)'{-1}'[List one file per line]'
        '(-g)'{-g}'[Like -l, but omit owner]'
        '(-o)'{-o}'[Like -l, but omit group]'
        '(-C)'{-C}'[List entries in columns]'
        '(-x)'{-x}'[List entries by lines instead of by columns]'
        '(-n --table)'{-n,--table}'[Table format with name and size]'
        '(-N --two-column)'{-N,--two-column}'[Compact two-column format]'
        '(-T --table-meta)'{-T,--table-meta}'[Table with metadata]'
        '(-k --tree)'{-k,--tree}'[Display as tree structure]'
        '(-K)'{-K}'[Tree view with file sizes]'
        '(-z)'{-z}'[Zebra striped long listing]'
        '(-Z)'{-Z}'[Zebra with metadata]'
        '(-R --recursive)'{-R,--recursive}'[Recursively list directories]'
        '(-d --dirs-first)'{-d,--dirs-first}'[List directories before files]'
        '--group-directories-first[List directories before files]'
        '(-F --classify)'{-F,--classify}'[Append indicator to entries]'
        '(-f)'{-f}'[Do not sort, enable -a, disable -l]'
        '(-q --hide-control-chars)'{-q,--hide-control-chars}'[Hide non-printable characters]'
        '(-Q --quote-name)'{-Q,--quote-name}'[Enclose entry names in double quotes]'
        '(-b --escape)'{-b,--escape}'[Print C-style escapes for non-printable chars]'
        '(-P --show-control-chars)'{-P,--show-control-chars}'[Show non-printable characters]'
        '(-i --inode)'{-i,--inode}'[Print inode number]'
        '(-D --dired)'{-D,--dired}'[Generate output for Emacs dired mode]'
        '(-H --human-readable)'{-H,--human-readable}'[Print sizes in human readable format]'
        '(--si)'--si'[Like -H but use 1000 instead of 1024]'
        '(--git)'--git'[Show git status]'
        '(--no-git)'--no-git'[Disable git integration]'
        '(--stats)'--stats'[Show summary statistics]'
        '(--no-icons)'--no-icons'[Disable file type icons]'
        '(--icons)'--icons'[When to show icons]:when:(always auto never)'
        '(--color)'--color'[When to colorize]:when:(always auto never)'
        '(--color-dirs)'--color-dirs'[Color for directories]:color:(blue green red yellow cyan magenta white black bright-blue bright-green bright-red bright-yellow bright-cyan bright-magenta bright-white)'
        '(--color-files)'--color-files'[Color for regular files]:color:(blue green red yellow cyan magenta white black bright-blue bright-green bright-red bright-yellow bright-cyan bright-magenta bright-white)'
        '(--time-style)'--time-style'[Time format]:style:(full-iso long-iso iso relative)'
        '(--block-size)'--block-size'[Block size for sizes]:size:(1K 1M 1G 1T 1P)'
        '(--quoting-style)'--quoting-style'[Quoting style]:style:(literal shell shell-always shell-escape escape locale clocale)'
        '(--indicator-style)'--indicator-style'[Add indicator to directories]:style:(none slash file-type classify)'
        '(--format)'--format'[Output format]:format:(across commas horizontal long single-column verbose vertical)'
        '(--width)'--width'[Set output width]:width'
        '(--sort)'--sort'[Sort by]:sort:(name size time extension type)'
        '(-r --reverse)'{-r,--reverse}'[Reverse sort order]'
        '(--hyperlink)'--hyperlink'[Show hyperlinks]:when:(always auto never)'
    )
    
    _arguments -s $opts '*::path:_files'
}

# Install the completion
if [[ "$zsh_eval_context" == "toplevel" ]] || [[ -o login ]]; then
    _li "$@"
fi
