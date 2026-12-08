;=======================================================================
;
;	NES Sound Driver & library (NSD.lib)	Library Functions
;
;-----------------------------------------------------------------------
;
;	Copyright (c) 2012 A.Watanabe (S.W.), All rights reserved.
;	For conditions of distribution and use, see copyright notice
;	  in "nsd.h" or "nsd.inc".
;
;=======================================================================

	.setcpu		"6502"

	.export		_nsd_set_dpcm
.ifdef	F4A
	.export		_nsd_set_f4a
.endif

	.import		nsd_work
	.importzp	nsd_work_zp

	.include	"nes.inc"
	.include	"nsddef.inc"
	.include	"macro.inc"


.code
;=======================================================================
;	void	__fastcall__	nsd_set_dpcm(nsd_dpcm* dpcm);
;-----------------------------------------------------------------------
;<<Contents>>
;	Set the Delta PCM information.
;<<Input>>
;	ax	Pointer of the Delta PCM information.
;<<Output>>
;	nothing
;=======================================================================
.proc	_nsd_set_dpcm: near

	sta	__dpcm_info + 0
	stx	__dpcm_info + 1

	rts
.endproc

.ifdef	F4A
;=======================================================================
;	void	__fastcall__	nsd_set_f4a(void* f4a_info);
;-----------------------------------------------------------------------
;<<Contents>>
;	Set the F4A information table (8 bytes per sample).
;<<Input>>
;	ax	Pointer of the F4A information table.
;=======================================================================
.proc	_nsd_set_f4a: near

	sta	__f4a_info + 0
	stx	__f4a_info + 1

	rts
.endproc
.endif
