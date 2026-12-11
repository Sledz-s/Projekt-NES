	.zeropage	__rc0
	.zeropage	__rc1
	.zeropage	__rc2
	.zeropage	__rc3
	.zeropage	__rc4
	.zeropage	__rc5
	.zeropage	__rc6
	.zeropage	__rc7
	.zeropage	__rc8
	.zeropage	__rc9
	.zeropage	__rc10
	.zeropage	__rc11
	.zeropage	__rc12
	.zeropage	__rc13
	.zeropage	__rc14
	.zeropage	__rc15
	.zeropage	__rc16
	.zeropage	__rc17
	.zeropage	__rc18
	.zeropage	__rc19
	.zeropage	__rc20
	.zeropage	__rc21
	.zeropage	__rc22
	.zeropage	__rc23
	.zeropage	__rc24
	.zeropage	__rc25
	.zeropage	__rc26
	.zeropage	__rc27
	.zeropage	__rc28
	.zeropage	__rc29
	.zeropage	__rc30
	.zeropage	__rc31
	.file	"ld-temp.o"
                                        ; Start of file scope inline assembly
	.text
	.globl	__get_current_stack_top
__get_current_stack_top:
	lda	__rc0
	ldx	__rc1
	rts
                                        ; End of file scope inline assembly
	.section	.text.nmi,"ax",@progbits
	.globl	nmi                             ; -- Begin function nmi
	.type	nmi,@function
nmi:                                    ; @nmi
; %bb.0:
	cld
	pha
	clc
	lda	__rc1
	adc	#255
	sta	__rc1
	pla
	pha
	txa
	pha
	tya
	pha
	ldy	#mos16hi(oam_buffer)
	ldx	#0
	stx	8195
	sty	16404
	ldy	mos8(palette_flag)
	cpy	#1
	bne	.LBB0_4
; %bb.1:
	ldy	8194
	ldy	#63
	sty	8198
	stx	8198
	ldy	#0
.LBB0_2:                                ; =>This Inner Loop Header: Depth=1
	lda	mos8(current_palette),y
	sta	8199
	iny
	cpy	#32
	bne	.LBB0_2
; %bb.3:
	ldy	#0
	sty	mos8(palette_flag)
.LBB0_4:
	ldy	8194
	stx	8197
	stx	8197
	ldy	#136
	sty	8192
	ldy	#30
	sty	8193
	ldy	#1
	sty	mos8(nmi_ready)
	stx	57344
	ldy	#79
	sty	49152
	stx	49153
	stx	57345
	pla
	tay
	pla
	tax
	pla
	pha
	clc
	lda	__rc1
	adc	#1
	sta	__rc1
	pla
	rti
.Lfunc_end0:
	.size	nmi, .Lfunc_end0-nmi
                                        ; -- End function
	.section	.text.irq,"ax",@progbits
	.globl	irq                             ; -- Begin function irq
	.type	irq,@function
irq:                                    ; @irq
; %bb.0:
	cld
	pha
	clc
	lda	__rc1
	adc	#255
	sta	__rc1
	pla
	pha
	txa
	pha
	tya
	pha
	ldx	#0
	stx	57344
	ldx	8194
	ldx	8197
	inx
	stx	8197
	ldx	8197
	inx
	stx	8197
	pla
	tay
	pla
	tax
	pla
	pha
	clc
	lda	__rc1
	adc	#1
	sta	__rc1
	pla
	rti
.Lfunc_end1:
	.size	irq, .Lfunc_end1-irq
                                        ; -- End function
	.section	.text.main,"ax",@progbits
	.globl	main                            ; -- Begin function main
	.type	main,@function
main:                                   ; @main
; %bb.0:
	ldx	#0
	stx	8192
	stx	8193
.LBB2_1:                                ; =>This Inner Loop Header: Depth=1
	ldx	8194
	bpl	.LBB2_1
.LBB2_2:                                ; =>This Inner Loop Header: Depth=1
	ldx	8194
	bpl	.LBB2_2
; %bb.3:
	lda	mos8(MMC3_bank_select)
	and	#127
	sta	mos8(MMC3_bank_select)
	ldx	mos8(MMC3_bank_select)
	stx	32768
	ldx	#0
	stx	40960
	ldy	#128
	sty	40961
	stx	32768
	stx	32769
	ldy	#1
	sty	32768
	iny
	sty	32769
	sty	32768
	ldy	#4
	sty	32769
	lda	#3
	sta	32768
	lda	#5
	sta	32769
	sta	__rc3
	sty	32768
	sty	__rc2
	lda	#6
	sta	32769
	ldy	__rc3
	sty	32768
	ldy	#7
	sty	32769
	stx	57344
	ldy	8194
	ldy	#32
	sty	8198
	stx	8198
	txa
	ldy	__rc2
.LBB2_4:                                ; =>This Inner Loop Header: Depth=1
	ldx	#0
	stx	8199
	clc
	adc	#255
	cmp	#255
	bne	.LBB2_6
; %bb.5:                                ;   in Loop: Header=BB2_4 Depth=1
	dey
.LBB2_6:                                ;   in Loop: Header=BB2_4 Depth=1
	cpy	#0
	bne	.LBB2_4
; %bb.7:                                ;   in Loop: Header=BB2_4 Depth=1
	tax
	bne	.LBB2_4
; %bb.8:
	ldx	8194
	ldx	#33
	stx	8198
	ldx	#74
	stx	8198
	ldx	#1
	stx	8199
	dex
	lda	#15
.LBB2_9:                                ; =>This Inner Loop Header: Depth=1
	sta	mos8(current_palette),x
	inx
	cpx	#32
	bne	.LBB2_9
; %bb.10:
	ldx	#42
	stx	mos8(current_palette+1)
	ldx	#33
	stx	mos8(current_palette+17)
	ldx	#1
	stx	mos8(palette_flag)
	lda	mos8(MMC3_bank_select)
	and	#248
	ora	#2
	sta	mos8(MMC3_bank_select)
	ldx	mos8(MMC3_bank_select)
	stx	32768
	ldx	#0
	stx	32769
	ldx	#128
	stx	8192
	ldx	#40
	stx	__rc22
	ldx	#0
	stx	__rc30
	stx	__rc31
	stx	__rc29
	stx	mos8(.Lmain_zp_stk)             ; 1-byte Folded Spill
	txa
	tay
	ldx	#40
	stx	__rc23
	tax
	stx	__rc24
	tax
	stx	__rc28
	jmp	.LBB2_94
.LBB2_11:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	__rc31
	inx
	txa
	sec
	sbc	#5
	ldy	__rc29
	bvc	.LBB2_15
; %bb.12:                               ;   in Loop: Header=BB2_94 Depth=1
	stx	__rc2
	eor	#128
	jmp	.LBB2_16
.LBB2_13:                               ;   in Loop: Header=BB2_94 Depth=1
	dex
	txa
	sec
	sbc	#252
	bvc	.LBB2_17
; %bb.14:                               ;   in Loop: Header=BB2_94 Depth=1
	stx	__rc2
	eor	#128
	jmp	.LBB2_18
.LBB2_15:                               ;   in Loop: Header=BB2_94 Depth=1
	stx	__rc2
.LBB2_16:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#4
	cmp	#0
	bpl	.LBB2_21
	jmp	.LBB2_22
.LBB2_17:                               ;   in Loop: Header=BB2_94 Depth=1
	stx	__rc2
.LBB2_18:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#252
	cmp	#0
	bmi	.LBB2_21
	jmp	.LBB2_22
.LBB2_19:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#0
	stx	__rc2
	lda	__rc31
	bpl	.LBB2_22
; %bb.20:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	__rc31
	inx
.LBB2_21:                               ;   in Loop: Header=BB2_94 Depth=1
	stx	__rc2
.LBB2_22:                               ;   in Loop: Header=BB2_94 Depth=1
	clc
	lda	__rc27
	adc	__rc2
	bpl	.LBB2_29
; %bb.23:                               ;   in Loop: Header=BB2_94 Depth=1
	cmp	#253
	sta	__rc3
	bcs	.LBB2_25
; %bb.24:                               ;   in Loop: Header=BB2_94 Depth=1
	lda	#252
.LBB2_25:                               ;   in Loop: Header=BB2_94 Depth=1
	clc
	adc	#3
	ldy	__rc3
	sec
	sbc	__rc3
	sta	__rc5
	lsr
	lsr
	eor	#255
	sta	__rc3
	bpl	.LBB2_27
; %bb.26:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#255
	jmp	.LBB2_28
.LBB2_27:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#0
.LBB2_28:                               ;   in Loop: Header=BB2_94 Depth=1
	stx	__rc4
	clc
	lda	__rc23
	adc	__rc3
	sta	__rc23
	lda	__rc24
	adc	__rc4
	sta	__rc24
	lda	__rc5
	and	#252
	sta	__rc3
	clc
	tya
	adc	__rc3
	clc
	adc	#4
	ldy	__rc29
.LBB2_29:                               ;   in Loop: Header=BB2_94 Depth=1
	sec
	sta	__rc6
	sbc	#4
	bvc	.LBB2_31
; %bb.30:                               ;   in Loop: Header=BB2_94 Depth=1
	eor	#128
.LBB2_31:                               ;   in Loop: Header=BB2_94 Depth=1
	tax
	bmi	.LBB2_37
; %bb.32:                               ;   in Loop: Header=BB2_94 Depth=1
	sec
	lda	__rc6
	sbc	#7
	sta	__rc3
	ldx	#0
	bcs	.LBB2_34
; %bb.33:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#1
.LBB2_34:                               ;   in Loop: Header=BB2_94 Depth=1
	lda	#0
	cpx	#0
	bne	.LBB2_36
; %bb.35:                               ;   in Loop: Header=BB2_94 Depth=1
	lda	__rc3
.LBB2_36:                               ;   in Loop: Header=BB2_94 Depth=1
	clc
	adc	#3
	sta	__rc3
	tax
	lsr	__rc3
	lsr	__rc3
	lda	__rc23
	clc
	adc	__rc3
	sta	__rc23
	lda	__rc24
	adc	#0
	sta	__rc24
	clc
	lda	__rc6
	adc	#252
	sta	__rc4
	txa
	and	#124
	sta	__rc3
	sec
	lda	__rc4
	sbc	__rc3
	sta	__rc6
	inc	__rc23
	bne	.LBB2_37
	jmp	.LBB2_104
.LBB2_37:                               ;   in Loop: Header=BB2_94 Depth=1
	lda	__rc8
	and	#1
	beq	.LBB2_40
; %bb.38:                               ;   in Loop: Header=BB2_94 Depth=1
	lda	__rc30
	and	#1
	bne	.LBB2_40
; %bb.39:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#15
	stx	__rc3
	lda	__rc28
	beq	.LBB2_42
	jmp	.LBB2_46
.LBB2_40:                               ;   in Loop: Header=BB2_94 Depth=1
	lda	__rc28
	beq	.LBB2_42
; %bb.41:                               ;   in Loop: Header=BB2_94 Depth=1
	sty	__rc3
	bit	__set_v
	lda	mos8(.Lmain_zp_stk)             ; 1-byte Folded Reload
	jmp	.LBB2_64
.LBB2_42:                               ;   in Loop: Header=BB2_94 Depth=1
	dey
	sec
	tya
	sbc	#248
	bvc	.LBB2_44
; %bb.43:                               ;   in Loop: Header=BB2_94 Depth=1
	eor	#128
.LBB2_44:                               ;   in Loop: Header=BB2_94 Depth=1
	sty	__rc3
	tax
	bpl	.LBB2_46
; %bb.45:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#248
	stx	__rc3
.LBB2_46:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	mos8(.Lmain_zp_stk)             ; 1-byte Folded Reload
	txa
	sec
	sbc	__rc3
	bpl	.LBB2_53
; %bb.47:                               ;   in Loop: Header=BB2_94 Depth=1
	cmp	#253
	bcs	.LBB2_49
; %bb.48:                               ;   in Loop: Header=BB2_94 Depth=1
	lda	#252
.LBB2_49:                               ;   in Loop: Header=BB2_94 Depth=1
	clc
	adc	__rc3
	clc
	adc	#3
	stx	__rc4
	sec
	sbc	__rc4
	tay
	lsr
	lsr
	eor	#255
	sta	__rc4
	bpl	.LBB2_51
; %bb.50:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#255
	jmp	.LBB2_52
.LBB2_51:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#0
.LBB2_52:                               ;   in Loop: Header=BB2_94 Depth=1
	stx	__rc5
	clc
	lda	__rc22
	adc	__rc4
	sta	__rc22
	lda	__rc25
	adc	__rc5
	sta	__rc25
	tya
	and	#252
	sta	__rc4
	clc
	lda	mos8(.Lmain_zp_stk)             ; 1-byte Folded Reload
	adc	__rc4
	clc
	adc	#4
	sec
	sbc	__rc3
.LBB2_53:                               ;   in Loop: Header=BB2_94 Depth=1
	tay
	sec
	sbc	#4
	bvc	.LBB2_55
; %bb.54:                               ;   in Loop: Header=BB2_94 Depth=1
	eor	#128
.LBB2_55:                               ;   in Loop: Header=BB2_94 Depth=1
	clv
	tax
	bmi	.LBB2_63
; %bb.56:                               ;   in Loop: Header=BB2_94 Depth=1
	sec
	tya
	sbc	#7
	sta	__rc4
	ldx	#0
	bcs	.LBB2_58
; %bb.57:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#1
.LBB2_58:                               ;   in Loop: Header=BB2_94 Depth=1
	lda	#0
	cpx	#0
	bne	.LBB2_60
; %bb.59:                               ;   in Loop: Header=BB2_94 Depth=1
	lda	__rc4
.LBB2_60:                               ;   in Loop: Header=BB2_94 Depth=1
	clc
	adc	#3
	tax
	lsr
	lsr
	sta	__rc4
	lda	__rc22
	clc
	adc	__rc4
	sta	__rc22
	lda	__rc25
	adc	#0
	inc	__rc22
	bne	.LBB2_62
; %bb.61:                               ;   in Loop: Header=BB2_94 Depth=1
	clc
	adc	#1
.LBB2_62:                               ;   in Loop: Header=BB2_94 Depth=1
	sta	__rc25
	clc
	tya
	adc	#252
	tay
	txa
	and	#124
	sta	__rc4
	sec
	tya
	sbc	__rc4
	clv
	jmp	.LBB2_64
.LBB2_63:                               ;   in Loop: Header=BB2_94 Depth=1
	tya
.LBB2_64:                               ;   in Loop: Header=BB2_94 Depth=1
	ldy	__rc25
	bne	.LBB2_69
; %bb.65:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	__rc22
	cpx	#170
	bcc	.LBB2_67
.LBB2_66:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#170
	stx	__rc22
	bit	__set_v
	lda	#0
	sta	__rc3
	tay
.LBB2_67:                               ;   in Loop: Header=BB2_94 Depth=1
	bvc	.LBB2_70
; %bb.68:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#1
	jmp	.LBB2_71
.LBB2_69:                               ;   in Loop: Header=BB2_94 Depth=1
	cpy	#0
	bcs	.LBB2_66
	jmp	.LBB2_67
.LBB2_70:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#0
.LBB2_71:                               ;   in Loop: Header=BB2_94 Depth=1
	sty	__rc7
	ldy	mos8(demo_update.previous_grounded)
	stx	__rc4
	cpy	__rc4
	beq	.LBB2_75
; %bb.72:                               ;   in Loop: Header=BB2_94 Depth=1
	ldy	#43
	bvs	.LBB2_74
; %bb.73:                               ;   in Loop: Header=BB2_94 Depth=1
	ldy	#42
.LBB2_74:                               ;   in Loop: Header=BB2_94 Depth=1
	sty	mos8(current_color)
	ldy	mos8(current_color)
	sty	mos8(current_palette+1)
	ldy	#1
	sty	mos8(palette_flag)
	stx	mos8(demo_update.previous_grounded)
.LBB2_75:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#1
	bvs	.LBB2_77
; %bb.76:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#0
.LBB2_77:                               ;   in Loop: Header=BB2_94 Depth=1
	stx	__rc28
	sta	mos8(.Lmain_zp_stk)             ; 1-byte Folded Spill
	ldx	#64
	lda	#0
	ldy	#255
	sty	__rc4
.LBB2_78:                               ;   Parent Loop BB2_94 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	tay
	sta	__rc5
	lda	__rc4
	sta	oam_buffer,y
	lda	__rc5
	clc
	adc	#4
	dex
	bne	.LBB2_78
; %bb.79:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	#0
	ldy	#0
	sty	__rc9
	sty	__rc5
	ldy	__rc7
.LBB2_80:                               ;   Parent Loop BB2_94 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	lda	__rc5
	cmp	#64
	bcc	.LBB2_81
	jmp	.LBB2_93
.LBB2_81:                               ;   in Loop: Header=BB2_80 Depth=2
	lda	__rc23
	clc
	adc	mos8(metasprite+3),x
	sta	__rc10
	lda	__rc24
	adc	#0
	sta	__rc12
	lda	__rc22
	clc
	adc	mos8(metasprite),x
	ldy	#1
	bcs	.LBB2_83
; %bb.82:                               ;   in Loop: Header=BB2_80 Depth=2
	ldy	#0
.LBB2_83:                               ;   in Loop: Header=BB2_80 Depth=2
	sty	__rc4
	sta	__rc11
	ldy	__rc12
	cpy	#1
	bne	.LBB2_85
; %bb.84:                               ;   in Loop: Header=BB2_80 Depth=2
	ldy	__rc10
	cpy	#0
	bcc	.LBB2_86
	jmp	.LBB2_91
.LBB2_85:                               ;   in Loop: Header=BB2_80 Depth=2
	cpy	#1
	bcc	.LBB2_86
	jmp	.LBB2_91
.LBB2_86:                               ;   in Loop: Header=BB2_80 Depth=2
	lda	__rc7
	ldy	__rc4
	cpy	#1
	adc	#0
	ldy	__rc11
	cmp	#0
	bne	.LBB2_88
; %bb.87:                               ;   in Loop: Header=BB2_80 Depth=2
	cpy	#0
	bne	.LBB2_88
	jmp	.LBB2_91
.LBB2_88:                               ;   in Loop: Header=BB2_80 Depth=2
	tay
	beq	.LBB2_89
	jmp	.LBB2_92
.LBB2_89:                               ;   in Loop: Header=BB2_80 Depth=2
	ldy	__rc11
	cpy	#241
	bcs	.LBB2_91
.LBB2_90:                               ;   in Loop: Header=BB2_80 Depth=2
	ldy	__rc5
	sty	__rc4
	asl	__rc4
	lda	#0
	rol
	asl	__rc4
	rol
	sta	__rc5
	lda	#mos16lo(oam_buffer)
	clc
	adc	__rc4
	sta	__rc4
	lda	#mos16hi(oam_buffer)
	adc	__rc5
	sta	__rc5
	lda	mos8(metasprite+1),x
	sta	__rc12
	ldy	mos8(metasprite+2),x
	sty	__rc13
	lda	__rc11
	clc
	adc	#255
	ldy	#0
	sta	(__rc4),y
	iny
	lda	__rc12
	sta	(__rc4),y
	iny
	lda	__rc13
	sta	(__rc4),y
	iny
	lda	__rc10
	sta	(__rc4),y
	ldy	__rc9
	iny
	sty	__rc9
	sty	__rc5
.LBB2_91:                               ;   in Loop: Header=BB2_80 Depth=2
	ldy	__rc7
	clc
	txa
	adc	#4
	tax
	cmp	#16
	beq	.LBB2_93
	jmp	.LBB2_80
.LBB2_92:                               ;   in Loop: Header=BB2_80 Depth=2
	cmp	#0
	bcs	.LBB2_91
	jmp	.LBB2_90
.LBB2_93:                               ;   in Loop: Header=BB2_94 Depth=1
	ldx	__rc8
	stx	__rc30
	ldx	__rc2
	stx	__rc31
	ldx	__rc3
	stx	__rc29
	lda	__rc6
.LBB2_94:                               ; =>This Loop Header: Depth=1
                                        ;     Child Loop BB2_95 Depth 2
                                        ;     Child Loop BB2_97 Depth 2
                                        ;     Child Loop BB2_78 Depth 2
                                        ;     Child Loop BB2_80 Depth 2
	sty	__rc25
	sta	__rc27
	ldy	#0
.LBB2_95:                               ;   Parent Loop BB2_94 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	ldx	mos8(nmi_ready)
	beq	.LBB2_95
; %bb.96:                               ;   in Loop: Header=BB2_94 Depth=1
	lda	#0
	sta	mos8(nmi_ready)
	ldx	#1
	stx	16406
	tax
	sta	16406
	sty	__rc21
.LBB2_97:                               ;   Parent Loop BB2_94 Depth=1
                                        ; =>  This Inner Loop Header: Depth=2
	sta	__rc26
	lda	16406
	and	#1
	stx	__rc20
	stx	__rc2
	ldx	__rc21
	jsr	__ashlhi3
	sta	__rc2
	lda	__rc26
	ora	__rc2
	inc	__rc20
	ldx	__rc20
	ldy	__rc20
	cpy	#8
	bne	.LBB2_97
; %bb.98:                               ;   in Loop: Header=BB2_94 Depth=1
	sta	__rc8
	tax
	bpl	.LBB2_99
	jmp	.LBB2_11
.LBB2_99:                               ;   in Loop: Header=BB2_94 Depth=1
	cmp	#64
	ldy	__rc29
	ldx	__rc31
	bcc	.LBB2_100
	jmp	.LBB2_13
.LBB2_100:                              ;   in Loop: Header=BB2_94 Depth=1
	txa
	sec
	sbc	#1
	bvc	.LBB2_102
; %bb.101:                              ;   in Loop: Header=BB2_94 Depth=1
	eor	#128
.LBB2_102:                              ;   in Loop: Header=BB2_94 Depth=1
	cmp	#0
	bpl	.LBB2_103
	jmp	.LBB2_19
.LBB2_103:                              ;   in Loop: Header=BB2_94 Depth=1
	dex
	jmp	.LBB2_21
.LBB2_104:                              ;   in Loop: Header=BB2_94 Depth=1
	inc	__rc24
	jmp	.LBB2_37
.Lfunc_end2:
	.size	main, .Lfunc_end2-main
                                        ; -- End function
	.section	.text.exit,"ax",@progbits
	.globl	exit                            ; -- Begin function exit
	.type	exit,@function
exit:                                   ; @exit
; %bb.0:
	jsr	_fini
.LBB3_1:                                ; =>This Inner Loop Header: Depth=1
	jmp	.LBB3_1
.Lfunc_end3:
	.size	exit, .Lfunc_end3-exit
                                        ; -- End function
	.section	.text.__ashlhi3,"ax",@progbits
	.type	__ashlhi3,@function             ; -- Begin function __ashlhi3
__ashlhi3:                              ; @__ashlhi3
; %bb.0:
	stx	__rc3
	ldx	__rc2
	beq	.LBB6_3
; %bb.1:
	ldx	__rc2
.LBB6_2:                                ; =>This Inner Loop Header: Depth=1
	dex
	asl
	rol	__rc3
	cpx	#0
	bne	.LBB6_2
.LBB6_3:
	ldx	__rc3
	rts
.Lfunc_end4:
	.size	__ashlhi3, .Lfunc_end4-__ashlhi3
                                        ; -- End function
	.section	.text.memcpy,"ax",@progbits
	.weak	memcpy                          ; -- Begin function memcpy
	.type	memcpy,@function
memcpy:                                 ; @memcpy
; %bb.0:
	sta	__rc8
	txa
	bne	.LBB72_2
; %bb.1:
	lda	__rc8
	beq	.LBB72_11
.LBB72_2:
	ldy	#0
	lda	__rc2
	sta	__rc6
	lda	__rc3
	sta	__rc7
.LBB72_3:                               ; =>This Inner Loop Header: Depth=1
	lda	(__rc4),y
	sta	(__rc6),y
	inc	__rc6
	bne	.LBB72_5
; %bb.4:                                ;   in Loop: Header=BB72_3 Depth=1
	inc	__rc7
.LBB72_5:                               ;   in Loop: Header=BB72_3 Depth=1
	inc	__rc4
	bne	.LBB72_7
; %bb.6:                                ;   in Loop: Header=BB72_3 Depth=1
	inc	__rc5
.LBB72_7:                               ;   in Loop: Header=BB72_3 Depth=1
	lda	#255
	dec	__rc8
	cmp	__rc8
	bne	.LBB72_9
; %bb.8:                                ;   in Loop: Header=BB72_3 Depth=1
	dex
.LBB72_9:                               ;   in Loop: Header=BB72_3 Depth=1
	txa
	bne	.LBB72_3
; %bb.10:                               ;   in Loop: Header=BB72_3 Depth=1
	lda	__rc8
	bne	.LBB72_3
.LBB72_11:
	rts
.Lfunc_end5:
	.size	memcpy, .Lfunc_end5-memcpy
                                        ; -- End function
	.section	.text.__memset,"ax",@progbits
	.weak	__memset                        ; -- Begin function __memset
	.type	__memset,@function
__memset:                               ; @__memset
; %bb.0:
	ldy	__rc4
	bne	.LBB77_2
; %bb.1:
	cpx	#0
	beq	.LBB77_8
.LBB77_2:                               ; =>This Inner Loop Header: Depth=1
	ldy	#0
	sta	(__rc2),y
	inc	__rc2
	bne	.LBB77_4
; %bb.3:                                ;   in Loop: Header=BB77_2 Depth=1
	inc	__rc3
.LBB77_4:                               ;   in Loop: Header=BB77_2 Depth=1
	dex
	cpx	#255
	bne	.LBB77_6
; %bb.5:                                ;   in Loop: Header=BB77_2 Depth=1
	dec	__rc4
.LBB77_6:                               ;   in Loop: Header=BB77_2 Depth=1
	ldy	__rc4
	bne	.LBB77_2
; %bb.7:                                ;   in Loop: Header=BB77_2 Depth=1
	cpx	#0
	bne	.LBB77_2
.LBB77_8:
	rts
.Lfunc_end6:
	.size	__memset, .Lfunc_end6-__memset
                                        ; -- End function
	.type	nmi_ready,@object               ; @nmi_ready
	.section	.zp.bss,"aw",@nobits
nmi_ready:
	.byte	0                               ; 0x0
	.size	nmi_ready, 1

	.type	current_color,@object           ; @current_color
	.section	.zp.data,"aw",@progbits
current_color:
	.byte	42                              ; 0x2a
	.size	current_color, 1

	.type	oam_buffer,@object              ; @oam_buffer
	.section	.bss.oam_buffer,"aw",@nobits
	.p2align	8, 0x0
oam_buffer:
	.zero	256
	.size	oam_buffer, 256

	.type	metasprite,@object              ; @metasprite
	.section	.zp.data,"aw",@progbits
metasprite:
	.byte	0                               ; 0x0
	.byte	2                               ; 0x2
	.byte	0                               ; 0x0
	.byte	0                               ; 0x0
	.byte	8                               ; 0x8
	.byte	3                               ; 0x3
	.byte	0                               ; 0x0
	.byte	0                               ; 0x0
	.byte	0                               ; 0x0
	.byte	4                               ; 0x4
	.byte	0                               ; 0x0
	.byte	8                               ; 0x8
	.byte	8                               ; 0x8
	.byte	5                               ; 0x5
	.byte	0                               ; 0x0
	.byte	8                               ; 0x8
	.size	metasprite, 16

	.type	demo_update.previous_grounded,@object ; @demo_update.previous_grounded
demo_update.previous_grounded:
	.byte	255                             ; 0xff
	.size	demo_update.previous_grounded, 1

	.type	chr_page_0,@object              ; @chr_page_0
	.section	.chr_rom.0,"a",@progbits
	.globl	chr_page_0
chr_page_0:
	.ascii	"\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\377\377\377\377\377\377\377\377\000\000\000\000\000\000\000\000\007\037?\177\177\377\377\377\000\000\000\000\000\000\000\000\377\377\377\177\177?\037\007\000\000\000\000\000\000\000\000\340\370\374\376\376\377\377\377\000\000\000\000\000\000\000\000\377\377\377\376\376\374\370\340"
	.zero	1960
	.size	chr_page_0, 2048

	.type	chr_page_1,@object              ; @chr_page_1
	.section	.chr_rom.1,"a",@progbits
	.globl	chr_page_1
chr_page_1:
	.ascii	"\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\377\377\377\377\377\377\377\377\000\000\000\000\000\000\000\000\007\037?\177\177\377\377\377\000\000\000\000\000\000\000\000\377\377\377\177\177?\037\007\000\000\000\000\000\000\000\000\340\370\374\376\376\377\377\377\000\000\000\000\000\000\000\000\377\377\377\376\376\374\370\340"
	.zero	1960
	.size	chr_page_1, 2048

	.type	mmc3_previous_bank,@object      ; @mmc3_previous_bank
	.section	.bss.mmc3_previous_bank,"aw",@nobits
	.globl	mmc3_previous_bank
mmc3_previous_bank:
	.byte	0                               ; 0x0
	.size	mmc3_previous_bank, 1

	.type	MMC3_bank_select,@object        ; @MMC3_bank_select
	.section	.zp.bss,"aw",@nobits
MMC3_bank_select:
	.zero	1
	.size	MMC3_bank_select, 1

	.type	palette_flag,@object            ; @palette_flag
palette_flag:
	.byte	0                               ; 0x0
	.size	palette_flag, 1

	.type	current_palette,@object         ; @current_palette
current_palette:
	.zero	32
	.size	current_palette, 32

	.type	.Lzp_stack,@object              ; @zp_stack
	.section	.zp.noinit,"aw",@nobits
.Lzp_stack:
	.zero	5
	.size	.Lzp_stack, 5

.Lnmi_zp_stk = .Lzp_stack+3
	.size	.Lnmi_zp_stk, 2
.Lirq_zp_stk = .Lzp_stack+1
	.size	.Lirq_zp_stk, 2
.Lmain_zp_stk = .Lzp_stack
	.size	.Lmain_zp_stk, 1
	.ident	"clang version 24.0.0git (https://github.com/llvm-mos/llvm-mos a40207a371b60ff787ece46817d9c0f62eada719)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym nmi_ready
	.addrsig_sym current_color
	.addrsig_sym oam_buffer
	.addrsig_sym chr_page_0
	.addrsig_sym chr_page_1
	.addrsig_sym MMC3_bank_select
	.addrsig_sym palette_flag
	.addrsig_sym current_palette
	.addrsig_sym .Lzp_stack
	.section	.llvm_sympart,"",@llvm_sympart,unique,1
	.ascii	"contingent"
	.zero	1
	.long	memcpy
	.section	.llvm_sympart,"",@llvm_sympart,unique,2
	.ascii	"contingent"
	.zero	1
	.long	__memset
	;Declaring this symbol tells the CRT that there is something in .bss, so it may need to be zeroed.
	.globl	__do_zero_bss
	;Declaring this symbol tells the CRT that there is something in .zp.bss, so it may need to be zeroed.
	.globl	__do_zero_zp_bss
	;Declaring this symbol tells the CRT that there is something in .zp.data, so it may need to be copied from LMA to VMA.
	.globl	__do_copy_zp_data
	;Declaring this symbol tells the CRT that the stack pointer needs to be initialized.
	.globl	__do_init_stack
