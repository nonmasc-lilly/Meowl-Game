syn keyword ctKeyword   import extern choice actor exit end
syn keyword ctSpecial   version
syn match ctExecutable  /\$[a-zA-Z_][a-zA-Z0-9_]*/
syn match ctSprite      /%[a-zA-Z_][a-zA-Z0-9_]*/
syn match ctPunctuator  /[(),]/
syn match ctNumber      /\<[0-9]*\(\.[0-9]*\)\?\>/
syn match ctLabel       /[a-zA-Z_][a-zA-Z0-9_]*:/
syn region ctString     start=/"/ end=/"/ skip=/\\"/

hi def link ctKeyword           Keyword
hi def link ctSpecial           Special
hi def link ctExecutable        Identifier
hi def link ctSprite            Identifier
hi def link ctPunctuator        Special
hi def link ctNumber            Constant
hi def link ctLabel             Keyword
hi def link ctString            Constant
