/*******************************************************************************

			NES Sound Driver & Library	(NSD.lib)	MML Compiler

	F4A (Famicom 4bit ADPCM) extension: sample information table.
	Syntax follows FMP v4's ADPCM part (see doc/FMP4_ADPCM_FINDINGS.md).

*******************************************************************************/

#pragma once
#include "MusicItem.h"

/*
	F4A{
		"bank.pvi"			;PVI file (FMP: '# name)
		0, 3				;@0 = PVI entry 3  (Delta-N = the PVI default)
		1, 5, 12345			;@1 = entry 5, Delta-N override
		2, 7, 0, 2			;@2 = entry 7, default Delta-N (0), pan 2 (0:off 1:L 2:R 3:both)
		A 0,0, 58,0, 186,73	;FMP v4 style: Start lo,hi  Stop lo,hi  Delta-N lo,hi  (sample numbers are
		E 0,0, 0,58, 73,186	;  given in the order of the A / E lines, from 0; E = hi,lo order)
	}

	Output table, 8 bytes per sample number:
		+0 start (u16)  +2 end (u16)  +4 Delta-N (u16)  +6 reserved  +7 pan (register $41E1)
*/
class F4Ainfo :
	public MusicItem
{
private:
	bool					f_error;
	std::string				pviFile;
	std::vector<unsigned char>	pvi;				//the PVI file as it is (for NSFP)
	int						max_number;
	struct Sample {
		bool	used;
		bool	raw;		//defined by an A/E line (addresses given directly)
		int		entry;
		int		start, end;	//raw: addresses in 32-byte units (the PVI table format)
		int		delta;		//0 = PVI default
		int		pan;		//0..3
		Sample() : used(false), raw(false), entry(0), start(0), end(0), delta(0), pan(3) {}
	}						smp[256];
	int						next_raw;				//next sample number of an A/E line

public:
						F4Ainfo(MMLfile* MML, const _CHAR _strName[] = _T("==== [ F4Ainfo ]===="));
						~F4Ainfo(void);
				bool	isError(){return(f_error);};
				const std::vector<unsigned char>&	getPVI(){return(pvi);};
				const std::string&					getPVIName(){return(pviFile);};
};
