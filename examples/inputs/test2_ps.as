; file test2_ps.as

.entry STR
.extern fn3

MAIN:       add    r3, ARRY
            macr macro2
	    mov    *r6, L3
            sub    r1, r4
            cmp    r3, #-6
            bne    END
            add    r7, *r6
            jsr    fn3
	    endmacr
LOOP:       prn    #48
            lea    STR, r6
            inc    r6
            clr    M
	    macro2
            sub    L3, L3
.entry MAIN
            jmp    LOOP
END:        stop
STR:        .string "abcd"
ARRY:       .data   6, -9
            .data  -100
M:          .data  31
.extern L3

