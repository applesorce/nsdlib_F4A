/*******************************************************************************

			NES Sound Driver & Library	(NSD.lib)	MML Compiler

	F4A (Famicom 4bit ADPCM) extension: sample information table.

*******************************************************************************/

#include "StdAfx.h"
#include "F4Ainfo.h"

extern	OPSW*			cOptionSW;	//option information

F4Ainfo::F4Ainfo(MMLfile* MML, const _CHAR _strName[]):
	MusicItem(_strName),
	f_error(false),
	max_number(-1),
	next_raw(0)
{
	char	cData;

	m_id = 0;

	// find '{'
	MML->Chk_LeftCurlyBrace();

	// compile the block until '}'
	while(MML->GetChar_With_Chk_RightCurlyBrace(&cData)){
		MML->Back();

		try{
			cData = MML->GetChar();
			MML->Back();

			if(cData == '"'){
				//PVI file name
				if(!pviFile.empty()){
					MML->Err(_T("F4A: the PVI file is already specified."));
				}
				MML->GetString(&pviFile, false);

				FileInput	f;
				f.fileopen(pviFile.c_str(), &cOptionSW->m_pass_dmc);	//same search path as DMC
				if(f.isError() == true){
					throw mml_ios_failure(*MML, pviFile.c_str(), errno);
				}
				std::streamsize	sz = f.GetSize();
				pvi.resize((size_t)sz);
				f.read((char*)&pvi[0], sz);
				f.close();
				if(pvi.size() < 0x210 || memcmp(&pvi[0], "PVI2", 4) != 0){
					MML->Err(_T("F4A: the file is not a PVI2 file."));
					pvi.clear();
					f_error = true;
				}
			} else if((cData == 'A') || (cData == 'a') || (cData == 'E') || (cData == 'e')){
				//FMP v4 style sample definition (A: low,high order  E: high,low order)
				//  A|E  start,start,  stop,stop,  Delta-N,Delta-N        (0..255 each)
				//The sample numbers are given in the order of the A / E lines.
				bool	hi_first = ((cData == 'E') || (cData == 'e'));
				int		v[6];

				MML->GetChar();	//the letter
				for(int k = 0; k < 6; k++){
					if(k > 0){
						MML->Chk_Comma();
					}
					v[k] = MML->GetInt_With_Chk_Range(_T("F4A A/E parameter"), 0, 255);
				}
				int		n = next_raw++;
				if(n > 255){
					MML->Err(_T("F4A: too many A/E lines."));
				} else if(smp[n].used){
					MML->Err(_T("F4A: the sample number of this A/E line is already defined."));
				} else {
					int		a = hi_first ? ((v[0] << 8) | v[1]) : ((v[1] << 8) | v[0]);
					int		b = hi_first ? ((v[2] << 8) | v[3]) : ((v[3] << 8) | v[2]);
					int		c = hi_first ? ((v[4] << 8) | v[5]) : ((v[5] << 8) | v[4]);
					smp[n].used  = true;
					smp[n].raw   = true;
					smp[n].start = a;
					smp[n].end   = b;
					smp[n].delta = c;
					if(max_number < n){
						max_number = n;
					}
				}
			} else {
				//sample definition:  number, entry [, Delta-N [, pan]]
				int		n		= MML->GetInt_With_Chk_Range(_T("F4A sample number"), 0, 255);
				MML->Chk_Comma();
				int		entry	= MML->GetInt_With_Chk_Range(_T("PVI entry number"), 0, 127);
				int		delta	= 0;
				int		pan		= 3;

				cData = MML->GetChar();
				if(cData == ','){
					delta = MML->GetInt_With_Chk_Range(_T("F4A Delta-N (0 = PVI default)"), 0, 65535);
					cData = MML->GetChar();
					if(cData == ','){
						pan = MML->GetInt_With_Chk_Range(_T("F4A pan"), 0, 3);
					} else {
						MML->Back();
					}
				} else {
					MML->Back();
				}

				if(smp[n].used){
					MML->Err(_T("F4A: the sample number is already defined."));
				}
				smp[n].used	 = true;
				smp[n].raw	 = false;
				smp[n].entry = entry;
				smp[n].delta = delta;
				smp[n].pan	 = pan;
				if(max_number < n){
					max_number = n;
				}
			}
		} catch (mml_lack_parameter& e) {
			e.out_what();
		} catch (mml_ios_failure& e) {
			e.out_what();
			f_error = true;
		}
	}

	if(pvi.empty()){
		if(!f_error){
			MML->Err(_T("F4A: no PVI file is specified."));
		}
		f_error = true;
		return;
	}

	//build the table
	unsigned	count		= pvi[11];
	unsigned	def_delta	= pvi[8] | (pvi[9] << 8);

	if(max_number < 0){
		max_number = 0;
	}
	iSize = ((size_t)max_number + 1) * 8;
	code.resize(iSize);
	for(size_t i = 0; i < iSize; i++){
		code[i] = 0;
	}

	for(int i = 0; i <= max_number; i++){
		if(!smp[i].used){
			continue;
		}
		unsigned				d	= (smp[i].delta != 0) ? (unsigned)smp[i].delta : def_delta;
		if(smp[i].raw){
			code[i*8 + 0] = (char)(smp[i].start & 0xFF);
			code[i*8 + 1] = (char)(smp[i].start >> 8);
			code[i*8 + 2] = (char)(smp[i].end & 0xFF);
			code[i*8 + 3] = (char)(smp[i].end >> 8);
		} else {
			if((unsigned)smp[i].entry >= count){
				MML->Err(_T("F4A: the PVI entry number is out of range."));
				f_error = true;
				continue;
			}
			const unsigned char*	t	= &pvi[0x10 + 4 * smp[i].entry];
			code[i*8 + 0] = t[0];
			code[i*8 + 1] = t[1];
			code[i*8 + 2] = t[2];
			code[i*8 + 3] = t[3];
		}
		code[i*8 + 4] = (char)(d & 0xFF);
		code[i*8 + 5] = (char)(d >> 8);
		code[i*8 + 6] = 0;
		code[i*8 + 7] = (char)(((smp[i].pan & 1) ? 0x80 : 0) | ((smp[i].pan & 2) ? 0x40 : 0));
	}
}

F4Ainfo::~F4Ainfo(void)
{
}
