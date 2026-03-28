#ifndef TGA_READER_H
#define TGA_READER_H

#include "StandardIncludes.h"

class Asset;

#pragma pack(push, 1)
typedef struct
{
	char IDLength;
	char ColourMapType;
	char DataTypeCode;
	short int ColourMapStart;
	short int ColourMapLength;
	char ColourMapDepth;
	short int x_origin;
	short int y_origin;
	short Width;
	short Height;
	char BitsPerPixel;
	char ImageDescriptor;

} TGAHeader;

#pragma pack(pop)

typedef struct
{
	short Width;
	short Height;
	short BitsPerPixel;
	short DataOffset;

} ImageInfo;

class TGAReader
{
public:
	//Constructors/Destructors
	TGAReader();
	virtual ~TGAReader() {}

	//Methods
	void ProcessAsset(Asset* _rawTGA, ImageInfo* _imageInfo);
	Asset* LoadTGAFromFile(string _file, ImageInfo* _imageInfo);

private:
	TGAHeader m_header;
	Asset* m_data;
};
#endif //TGA_READER_H