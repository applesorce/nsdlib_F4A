// NSFP container writer (header-only). Same format as nsfplay_F4A's doc/NSFP_FORMAT.md:
//   file header block (256 bytes): "NSFP", version u16 (=1), reserved u16, chunk count u32, reserved u32, zero fill
//   per chunk: header block (256 bytes): type[4], flags u32 (bit0 = critical), payload size u32, CRC32 u32, zero fill
//              + payload zero-padded to a multiple of 256 bytes.   (all little-endian)
#pragma once

#include <cstdint>
#include <cstring>
#include <vector>

namespace nsfpw
{
	typedef std::vector<unsigned char> Bytes;

	static const size_t			BLOCK			= 256;
	static const unsigned int	FLAG_CRITICAL	= 1;

	inline unsigned int crc32(const unsigned char* p, size_t n)
	{
		unsigned int c = 0xFFFFFFFFu;
		for(size_t i = 0; i < n; i++){
			c ^= p[i];
			for(int k = 0; k < 8; k++){
				c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
			}
		}
		return ~c;
	}

	inline void wr32(Bytes& b, unsigned int v){ for(int i = 0; i < 4; i++){ b.push_back((v >> (8 * i)) & 255); } }
	inline void wr16(Bytes& b, unsigned int v){ b.push_back(v & 255); b.push_back((v >> 8) & 255); }
	inline void pad(Bytes& b){ while(b.size() % BLOCK){ b.push_back(0); } }

	inline void header(Bytes& out, unsigned int chunks)
	{
		out.push_back('N'); out.push_back('S'); out.push_back('F'); out.push_back('P');
		wr16(out, 1);
		wr16(out, 0);
		wr32(out, chunks);
		wr32(out, 0);
		pad(out);
	}

	inline void chunk(Bytes& out, const char type[4], unsigned int flags, const unsigned char* p, size_t n)
	{
		out.insert(out.end(), type, type + 4);
		wr32(out, flags);
		wr32(out, (unsigned int)n);
		wr32(out, crc32(p, n));
		pad(out);
		out.insert(out.end(), p, p + n);
		pad(out);
	}
}
