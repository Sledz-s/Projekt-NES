; ------------------------------

    .section .text.mmc3_bank, "ax", @progbits

; global
    .global mmc3_restore_bank
    .global mmc3_switch_bank

; include
    .extern mmc3_previous_bank

; ------------------------------
; code

mmc3_restore_bank:
    lda mmc3_previous_bank

mmc3_switch_bank:
    sta mmc3_previous_bank
    sta $8001
    rts