
macro __instr code, name, args&
    macro name? args
        db code
        match any, args
            dd args
        end match
    end macro
end macro

__instr 0x00, import, sprite, string
__instr 0x01, extern, function
__instr 0x02, choice_begin
__instr 0x03, choice, ptr, string
__instr 0x04, choice_end
__instr 0x05, goto, ptr
__instr 0x06, execute, function, ptr
__instr 0x07, actor, index, string
__instr 0x08, speak, actor, string
__instr 0x09, sprite, actor, _sprite
__instr 0x0A, move, actor, x, y
__instr 0x0B, exit

macro version? v
    db 0xFE, v
end macro

macro strdef? name, data&
    label name
    db data, 0
end macro

_start:
    version 0
    import 0, meowl.sprite
    actor  0, meowl.name
    sprite 0, 0
    speak  0, meowl.line
    exit

strdef meowl.sprite, "@"
strdef meowl.name, "Meowl"
strdef meowl.line, "mow (the e is silent)."
