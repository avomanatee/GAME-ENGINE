#ifndef WAV_DRAW_H
#define WAV_DRAW_H

#include "StandardIncludes.h"

class Renderer;
class Asset;

#pragma pack(push,1)
typedef struct
{
	//RIFF Header
	char RIFFHeader[4];
	unsigned int WavSize;
	char WavHeader[4];

	//Format Header
	char FMTHeader[4];
	unsigned int FMTChunkSize;
	unsigned short AudioFormat;
	unsigned short NumChannels;
	unsigned int SampleRate;
	unsigned int ByteRate;
	unsigned short SampleAlignment;
	unsigned short BitDepth;

	//Data
	char DataHeader[4];
	unsigned int DataBytes;

} WAVHeader;
#pragma pack(pop)

class WAVDraw
{
public:
	WAVDraw();
	virtual ~WAVDraw();

	//Methods
	void DrawWave(Asset* _rawWav, Renderer* _renderer, float _yZoom);

private:
	//Methods
	bool CompareFileExt(string _source, string _ext);
	void IntegrityChecks(Asset* _rawWav);

	//Members
	WAVHeader m_header;
	Asset* m_data;
	SDL_Point m_wSize;
	int m_stepSize;
	short* m_wavData;
	int m_xPos;
	SDL_Point m_prevLeft;
	SDL_Point m_prevRight;

};

#endif // !WAV_DRAW_H
