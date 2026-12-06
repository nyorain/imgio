#include <imgio/image.hpp>
#include <imgio/stream.hpp>
#include <imgio/allocation.hpp>
#include <imgio/format.hpp>
#include <dlg/dlg.hpp>
#include <memory>
#include "../format_utils.h"

namespace imgio {

// header dwFlags
typedef enum DDSD_FLAGS {
	DDSD_CAPS			= 0x1,
	DDSD_HEIGHT			= 0x2,
	DDSD_WIDTH			= 0x4,
	DDSD_PITCH			= 0x8,
	DDSD_PIXELFORMAT	= 0x1000,
	DDSD_MIPMAPCOUNT	= 0x20000,
	DDSD_LINEARSIZE		= 0x80000,
	DDSD_DEPTH			= 0x800000
} DDSD_FLAGS;

// header dwCaps
typedef enum DDSC_FLAGS {
	DDSCAPS_COMPLEX	= 0x8,
	DDSCAPS_TEXTURE	= 0x1000,
	DDSCAPS_MIPMAP	= 0x400000
} DDSC_FLAGS;

// header dwCaps2
typedef enum DDSC_FLAGS2 {
	DDSCAPS2_CUBEMAP			= 0x200,
	DDSCAPS2_CUBEMAP_POSITIVEX	= 0x400,
	DDSCAPS2_CUBEMAP_NEGATIVEX	= 0x800,
	DDSCAPS2_CUBEMAP_POSITIVEY	= 0x1000,
	DDSCAPS2_CUBEMAP_NEGATIVEY	= 0x2000,
	DDSCAPS2_CUBEMAP_POSITIVEZ	= 0x4000,
	DDSCAPS2_CUBEMAP_NEGATIVEZ	= 0x8000,
	DDSCAPS2_VOLUME				= 0x200000
} DDSC_FLAGS2;



// pixel format dwFlags
typedef enum DDPF_FLAGS {
	DDPF_ALPHAPIXELS 	= 0x1,
	DDPF_ALPHA 			= 0x2,
	DDPF_FOURCC 		= 0x4,
	DDPF_RGB 			= 0x40,
	DDPF_YUV 			= 0x200,
	DDPF_LUMINANCE 		= 0x20000
} DDPF_FLAGS;


// DX10 dxgiFormat value
typedef enum DXGI_FORMAT {
	DXGI_FORMAT_UNKNOWN                     = 0,
	DXGI_FORMAT_R32G32B32A32_TYPELESS       = 1,
	DXGI_FORMAT_R32G32B32A32_FLOAT          = 2,
	DXGI_FORMAT_R32G32B32A32_UINT           = 3,
	DXGI_FORMAT_R32G32B32A32_SINT           = 4,
	DXGI_FORMAT_R32G32B32_TYPELESS          = 5,
	DXGI_FORMAT_R32G32B32_FLOAT             = 6,
	DXGI_FORMAT_R32G32B32_UINT              = 7,
	DXGI_FORMAT_R32G32B32_SINT              = 8,
	DXGI_FORMAT_R16G16B16A16_TYPELESS       = 9,
	DXGI_FORMAT_R16G16B16A16_FLOAT          = 10,
	DXGI_FORMAT_R16G16B16A16_UNORM          = 11,
	DXGI_FORMAT_R16G16B16A16_UINT           = 12,
	DXGI_FORMAT_R16G16B16A16_SNORM          = 13,
	DXGI_FORMAT_R16G16B16A16_SINT           = 14,
	DXGI_FORMAT_R32G32_TYPELESS             = 15,
	DXGI_FORMAT_R32G32_FLOAT                = 16,
	DXGI_FORMAT_R32G32_UINT                 = 17,
	DXGI_FORMAT_R32G32_SINT                 = 18,
	DXGI_FORMAT_R32G8X24_TYPELESS           = 19,
	DXGI_FORMAT_D32_FLOAT_S8X24_UINT        = 20,
	DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS    = 21,
	DXGI_FORMAT_X32_TYPELESS_G8X24_UINT     = 22,
	DXGI_FORMAT_R10G10B10A2_TYPELESS        = 23,
	DXGI_FORMAT_R10G10B10A2_UNORM           = 24,
	DXGI_FORMAT_R10G10B10A2_UINT            = 25,
	DXGI_FORMAT_R11G11B10_FLOAT             = 26,
	DXGI_FORMAT_R8G8B8A8_TYPELESS           = 27,
	DXGI_FORMAT_R8G8B8A8_UNORM              = 28,
	DXGI_FORMAT_R8G8B8A8_UNORM_SRGB         = 29,
	DXGI_FORMAT_R8G8B8A8_UINT               = 30,
	DXGI_FORMAT_R8G8B8A8_SNORM              = 31,
	DXGI_FORMAT_R8G8B8A8_SINT               = 32,
	DXGI_FORMAT_R16G16_TYPELESS             = 33,
	DXGI_FORMAT_R16G16_FLOAT                = 34,
	DXGI_FORMAT_R16G16_UNORM                = 35,
	DXGI_FORMAT_R16G16_UINT                 = 36,
	DXGI_FORMAT_R16G16_SNORM                = 37,
	DXGI_FORMAT_R16G16_SINT                 = 38,
	DXGI_FORMAT_R32_TYPELESS                = 39,
	DXGI_FORMAT_D32_FLOAT                   = 40,
	DXGI_FORMAT_R32_FLOAT                   = 41,
	DXGI_FORMAT_R32_UINT                    = 42,
	DXGI_FORMAT_R32_SINT                    = 43,
	DXGI_FORMAT_R24G8_TYPELESS              = 44,
	DXGI_FORMAT_D24_UNORM_S8_UINT           = 45,
	DXGI_FORMAT_R24_UNORM_X8_TYPELESS       = 46,
	DXGI_FORMAT_X24_TYPELESS_G8_UINT        = 47,
	DXGI_FORMAT_R8G8_TYPELESS               = 48,
	DXGI_FORMAT_R8G8_UNORM                  = 49,
	DXGI_FORMAT_R8G8_UINT                   = 50,
	DXGI_FORMAT_R8G8_SNORM                  = 51,
	DXGI_FORMAT_R8G8_SINT                   = 52,
	DXGI_FORMAT_R16_TYPELESS                = 53,
	DXGI_FORMAT_R16_FLOAT                   = 54,
	DXGI_FORMAT_D16_UNORM                   = 55,
	DXGI_FORMAT_R16_UNORM                   = 56,
	DXGI_FORMAT_R16_UINT                    = 57,
	DXGI_FORMAT_R16_SNORM                   = 58,
	DXGI_FORMAT_R16_SINT                    = 59,
	DXGI_FORMAT_R8_TYPELESS                 = 60,
	DXGI_FORMAT_R8_UNORM                    = 61,
	DXGI_FORMAT_R8_UINT                     = 62,
	DXGI_FORMAT_R8_SNORM                    = 63,
	DXGI_FORMAT_R8_SINT                     = 64,
	DXGI_FORMAT_A8_UNORM                    = 65,
	DXGI_FORMAT_R1_UNORM                    = 66,
	DXGI_FORMAT_R9G9B9E5_SHAREDEXP          = 67,
	DXGI_FORMAT_R8G8_B8G8_UNORM             = 68,
	DXGI_FORMAT_G8R8_G8B8_UNORM             = 69,
	DXGI_FORMAT_BC1_TYPELESS                = 70,
	DXGI_FORMAT_BC1_UNORM                   = 71,
	DXGI_FORMAT_BC1_UNORM_SRGB              = 72,
	DXGI_FORMAT_BC2_TYPELESS                = 73,
	DXGI_FORMAT_BC2_UNORM                   = 74,
	DXGI_FORMAT_BC2_UNORM_SRGB              = 75,
	DXGI_FORMAT_BC3_TYPELESS                = 76,
	DXGI_FORMAT_BC3_UNORM                   = 77,
	DXGI_FORMAT_BC3_UNORM_SRGB              = 78,
	DXGI_FORMAT_BC4_TYPELESS                = 79,
	DXGI_FORMAT_BC4_UNORM                   = 80,
	DXGI_FORMAT_BC4_SNORM                   = 81,
	DXGI_FORMAT_BC5_TYPELESS                = 82,
	DXGI_FORMAT_BC5_UNORM                   = 83,
	DXGI_FORMAT_BC5_SNORM                   = 84,
	DXGI_FORMAT_B5G6R5_UNORM                = 85,
	DXGI_FORMAT_B5G5R5A1_UNORM              = 86,
	DXGI_FORMAT_B8G8R8A8_UNORM              = 87,
	DXGI_FORMAT_B8G8R8X8_UNORM              = 88,
	DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM  = 89,
	DXGI_FORMAT_B8G8R8A8_TYPELESS           = 90,
	DXGI_FORMAT_B8G8R8A8_UNORM_SRGB         = 91,
	DXGI_FORMAT_B8G8R8X8_TYPELESS           = 92,
	DXGI_FORMAT_B8G8R8X8_UNORM_SRGB         = 93,
	DXGI_FORMAT_BC6H_TYPELESS               = 94,
	DXGI_FORMAT_BC6H_UF16                   = 95,
	DXGI_FORMAT_BC6H_SF16                   = 96,
	DXGI_FORMAT_BC7_TYPELESS                = 97,
	DXGI_FORMAT_BC7_UNORM                   = 98,
	DXGI_FORMAT_BC7_UNORM_SRGB              = 99,
	DXGI_FORMAT_AYUV                        = 100,
	DXGI_FORMAT_Y410                        = 101,
	DXGI_FORMAT_Y416                        = 102,
	DXGI_FORMAT_NV12                        = 103,
	DXGI_FORMAT_P010                        = 104,
	DXGI_FORMAT_P016                        = 105,
	DXGI_FORMAT_420_OPAQUE                  = 106,
	DXGI_FORMAT_YUY2                        = 107,
	DXGI_FORMAT_Y210                        = 108,
	DXGI_FORMAT_Y216                        = 109,
	DXGI_FORMAT_NV11                        = 110,
	DXGI_FORMAT_AI44                        = 111,
	DXGI_FORMAT_IA44                        = 112,
	DXGI_FORMAT_P8                          = 113,
	DXGI_FORMAT_A8P8                        = 114,
	DXGI_FORMAT_B4G4R4A4_UNORM              = 115,
	DXGI_FORMAT_P208                        = 130,
	DXGI_FORMAT_V208                        = 131,
	DXGI_FORMAT_V408                        = 132,
	DXGI_FORMAT_FORCE_UINT                  = 0xffffffff
} DXGI_FORMAT;

// DX10 resourceDimension value
typedef enum D3D10_RESOURCE_DIMENSION {
	D3D10_RESOURCE_DIMENSION_UNKNOWN    = 0,
	D3D10_RESOURCE_DIMENSION_BUFFER     = 1,
	D3D10_RESOURCE_DIMENSION_TEXTURE1D  = 2,
	D3D10_RESOURCE_DIMENSION_TEXTURE2D  = 3,
	D3D10_RESOURCE_DIMENSION_TEXTURE3D  = 4
} D3D10_RESOURCE_DIMENSION;

// DX10 miscFlag flags
typedef enum D3D10_RESOURCE_MISC_FLAG {
	D3D10_RESOURCE_MISC_GENERATE_MIPS		= 0x1,
	D3D10_RESOURCE_MISC_SHARED				= 0x2,
	D3D10_RESOURCE_MISC_TEXTURECUBE			= 0x4,
	D3D10_RESOURCE_MISC_SHARED_KEYEDMUTEX	= 0x10,
	D3D10_RESOURCE_MISC_GDI_COMPATIBLE		= 0x20
} D3D10_RESOURCE_MISC_FLAG;

// DX10 miscFlag flags
typedef enum D3D11_RESOURCE_MISC_FLAG {
	D3D11_RESOURCE_MISC_GENERATE_MIPS					= 0x1,
	D3D11_RESOURCE_MISC_SHARED							= 0x2,
	D3D11_RESOURCE_MISC_TEXTURECUBE						= 0x4,
	D3D11_RESOURCE_MISC_DRAWINDIRECT_ARGS				= 0x10,
	D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS			= 0x20,
	D3D11_RESOURCE_MISC_BUFFER_STRUCTURED				= 0x40,
	D3D11_RESOURCE_MISC_RESOURCE_CLAMP					= 0x80,
	D3D11_RESOURCE_MISC_SHARED_KEYEDMUTEX				= 0x100,
	D3D11_RESOURCE_MISC_GDI_COMPATIBLE					= 0x200,
	D3D11_RESOURCE_MISC_SHARED_NTHANDLE					= 0x800,
	D3D11_RESOURCE_MISC_RESTRICTED_CONTENT				= 0x1000,
	D3D11_RESOURCE_MISC_RESTRICT_SHARED_RESOURCE		= 0x2000,
	D3D11_RESOURCE_MISC_RESTRICT_SHARED_RESOURCE_DRIVER	= 0x4000,
	D3D11_RESOURCE_MISC_GUARDED							= 0x8000,
	D3D11_RESOURCE_MISC_TILE_POOL						= 0x20000,
	D3D11_RESOURCE_MISC_TILED							= 0x40000,
	D3D11_RESOURCE_MISC_HW_PROTECTED					= 0x80000
} D3D11_RESOURCE_MISC_FLAG;

// DX10 miscFlags2 flags
typedef enum DX10_MISC_FLAG {
	DDS_ALPHA_MODE_UNKNOWN			= 0x0,
	DDS_ALPHA_MODE_STRAIGHT			= 0x1,
	DDS_ALPHA_MODE_PREMULTIPLIED	= 0x2,
	DDS_ALPHA_MODE_OPAQUE			= 0x3,
	DDS_ALPHA_MODE_CUSTOM			= 0x4
} DX10_MISC_FLAG;



typedef struct DDS_PIXELFORMAT {
	uint32_t dwSize;
	uint32_t dwFlags;
	uint32_t dwFourCC;
	uint32_t dwRGBBitCount;
	uint32_t dwRBitMask;
	uint32_t dwGBitMask;
	uint32_t dwBBitMask;
	uint32_t dwABitMask;
} DDS_PIXELFORMAT;

typedef struct DDS_HEADER_DXT10 {
	DXGI_FORMAT					dxgiFormat;
	D3D10_RESOURCE_DIMENSION	resourceDimension;
	uint32_t					miscFlag;
	uint32_t					arraySize;
	uint32_t					miscFlags2;
} DDS_HEADER_DXT10;

typedef struct DDS_HEADER {
	uint32_t			dwSize;
	uint32_t			dwFlags;
	uint32_t			dwHeight;
	uint32_t			dwWidth;
	uint32_t			dwPitchOrLinearSize;
	uint32_t			dwDepth;
	uint32_t			dwMipMapCount;
	uint32_t			dwReserved1[11];
	DDS_PIXELFORMAT		ddspf;
	uint32_t			dwCaps;
	uint32_t			dwCaps2;
	uint32_t			dwCaps3;
	uint32_t			dwCaps4;
	uint32_t			dwReserved2;
} DDS_HEADER;

constexpr VkFormat dxgiFormatMap[] = {
	VK_FORMAT_UNDEFINED,

	VK_FORMAT_R32G32B32A32_UINT,
	VK_FORMAT_R32G32B32A32_SFLOAT,
	VK_FORMAT_R32G32B32A32_UINT,
	VK_FORMAT_R32G32B32A32_SINT,

	VK_FORMAT_R32G32B32_UINT,
	VK_FORMAT_R32G32B32_SFLOAT,
	VK_FORMAT_R32G32B32_UINT,
	VK_FORMAT_R32G32B32_SINT,

	VK_FORMAT_R16G16B16A16_UINT,
	VK_FORMAT_R16G16B16A16_SFLOAT,
	VK_FORMAT_R16G16B16A16_UNORM,
	VK_FORMAT_R16G16B16A16_UINT,
	VK_FORMAT_R16G16B16A16_SNORM,
	VK_FORMAT_R16G16B16A16_SINT,

	VK_FORMAT_R32G32_UINT,
	VK_FORMAT_R32G32_SFLOAT,
	VK_FORMAT_R32G32_UINT,
	VK_FORMAT_R32G32_SINT,

	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_R32G8X24_TYPELESS
	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_D32_FLOAT_S8X24_UINT
	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS
	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_X32_TYPELESS_G8X24_UINT

	VK_FORMAT_A2B10G10R10_UINT_PACK32,
	VK_FORMAT_A2B10G10R10_UNORM_PACK32,
	VK_FORMAT_A2B10G10R10_UINT_PACK32,

	VK_FORMAT_B10G11R11_UFLOAT_PACK32,

	VK_FORMAT_R8G8B8A8_UINT,
	VK_FORMAT_R8G8B8A8_UNORM,
	VK_FORMAT_R8G8B8A8_SRGB,
	VK_FORMAT_R8G8B8A8_UINT,
	VK_FORMAT_R8G8B8A8_SNORM,
	VK_FORMAT_R8G8B8A8_SINT,

	VK_FORMAT_R16G16_UINT,
	VK_FORMAT_R16G16_SFLOAT,
	VK_FORMAT_R16G16_UNORM,
	VK_FORMAT_R16G16_UINT,
	VK_FORMAT_R16G16_SNORM,
	VK_FORMAT_R16G16_SINT,

	VK_FORMAT_R32_UINT,
	VK_FORMAT_D32_SFLOAT,
	VK_FORMAT_R32_SFLOAT,
	VK_FORMAT_R32_UINT,
	VK_FORMAT_R32_SINT,

	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_R24G8_TYPELESS
	VK_FORMAT_D24_UNORM_S8_UINT,
	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_R24_UNORM_X8_TYPELESS
	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_X24_TYPELESS_G8_UINT

	VK_FORMAT_R8G8_UINT,
	VK_FORMAT_R8G8_UNORM,
	VK_FORMAT_R8G8_UINT,
	VK_FORMAT_R8G8_SNORM,
	VK_FORMAT_R8G8_SINT,

	VK_FORMAT_R16_UINT,
	VK_FORMAT_R16_SFLOAT,
	VK_FORMAT_D16_UNORM,
	VK_FORMAT_R16_UNORM,
	VK_FORMAT_R16_UINT,
	VK_FORMAT_R16_SNORM,
	VK_FORMAT_R16_SINT,

	VK_FORMAT_R8_UINT,
	VK_FORMAT_R8_UNORM,
	VK_FORMAT_R8_UINT,
	VK_FORMAT_R8_SNORM,
	VK_FORMAT_R8_SINT,

	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_A8_UNORM
	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_R1_UNORM
	VK_FORMAT_E5B9G9R9_UFLOAT_PACK32,
	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_R8G8_B8G8_UNORM
	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_G8R8_G8B8_UNORM

	VK_FORMAT_BC1_RGBA_UNORM_BLOCK,
	VK_FORMAT_BC1_RGBA_UNORM_BLOCK,
	VK_FORMAT_BC1_RGBA_SRGB_BLOCK,

	VK_FORMAT_BC2_UNORM_BLOCK,
	VK_FORMAT_BC2_UNORM_BLOCK,
	VK_FORMAT_BC2_SRGB_BLOCK,

	VK_FORMAT_BC3_UNORM_BLOCK,
	VK_FORMAT_BC3_UNORM_BLOCK,
	VK_FORMAT_BC3_SRGB_BLOCK,

	VK_FORMAT_BC4_UNORM_BLOCK,
	VK_FORMAT_BC4_UNORM_BLOCK,
	VK_FORMAT_BC4_SNORM_BLOCK,

	VK_FORMAT_BC5_UNORM_BLOCK,
	VK_FORMAT_BC5_UNORM_BLOCK,
	VK_FORMAT_BC5_SNORM_BLOCK,

	VK_FORMAT_R5G6B5_UNORM_PACK16,
	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_B5G5R5A1_UNORM

	VK_FORMAT_B8G8R8A8_UNORM,
	VK_FORMAT_B8G8R8A8_UNORM,
	VK_FORMAT_UNDEFINED, // DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM

	VK_FORMAT_B8G8R8A8_UINT,
	VK_FORMAT_B8G8R8A8_SRGB,
	VK_FORMAT_B8G8R8A8_UINT,
	VK_FORMAT_B8G8R8A8_SRGB,

	VK_FORMAT_BC6H_SFLOAT_BLOCK,
	VK_FORMAT_BC6H_UFLOAT_BLOCK,
	VK_FORMAT_BC6H_SFLOAT_BLOCK,

	VK_FORMAT_BC7_UNORM_BLOCK,
	VK_FORMAT_BC7_UNORM_BLOCK,
	VK_FORMAT_BC7_SRGB_BLOCK,
};

static_assert(dxgiFormatMap[DXGI_FORMAT_R16G16_TYPELESS] == VK_FORMAT_R16G16_UINT);
static_assert(dxgiFormatMap[DXGI_FORMAT_R32_SINT] == VK_FORMAT_R32_SINT);
static_assert(dxgiFormatMap[DXGI_FORMAT_R16_SINT] == VK_FORMAT_R16_SINT);
static_assert(dxgiFormatMap[DXGI_FORMAT_BC7_UNORM_SRGB] == VK_FORMAT_BC7_SRGB_BLOCK);

///////////////////////////////////////////////////////////////////////////////

class DDSReader : public ImageProvider {
public:
	Format format_;
	Vec3ui size_;
	u32 layerCount_ {};
	u32 mipCount_ {};
	u64 dataBegin_ {};
	bool cube_ {};
	mutable std::unique_ptr<Read> stream_;
	mutable std::vector<std::byte> tmpData_;

public:
	Vec3ui size() const noexcept override { return size_; }
	Format format() const noexcept override { return format_; }
	unsigned mipLevels() const noexcept override { return mipCount_; }
	unsigned layers() const noexcept override {
		auto cubeFac = cube_ ? 6u : 1u;
		return std::max(cubeFac * std::max(layerCount_, 1u), 1u);
	}
	bool cubemap() const noexcept override { return cube_; }

	// Returns the size for a single layer/face in the given mip level
	u64 faceSize(unsigned mip) const {
		auto w = std::max(size_.x >> mip, 1u);
		auto h = std::max(size_.y >> mip, 1u);
		auto d = std::max(size_.z >> mip, 1u);
		auto [bx, by, bz] = blockSize(format_);
		w = ceilDivide(w, bx);
		h = ceilDivide(h, by);
		d = ceilDivide(d, bz);
		return w * h * d * formatElementSize(format_);
	}

	u64 offset(unsigned mip = 0, unsigned layer = 0) const {
		errno = {};
		dlg_assert(mip < mipLevels());
		dlg_assert(layer < layers());

		// See https://learn.microsoft.com/en-us/windows/win32/direct3ddds/dx-graphics-dds-pguide#using-texture-arrays-in-direct3d-1011
		auto address = dataBegin_;
		for (auto a = 0u; a <= layer; ++a) {
			auto numMips = (a == layer) ? mip : mipCount_;
			for(auto i = 0u; i < numMips; ++i) {
				auto faceSize = this->faceSize(i);
				address += faceSize;
			}
		}

		return address;
	}

	span<const std::byte> read(unsigned mip, unsigned layer) const override {
		tmpData_.resize(faceSize(mip));
		read(tmpData_, mip, layer);
		return tmpData_;
	}

	u64 read(span<std::byte> data, unsigned mip, unsigned layer) const override {
		auto byteSize = this->faceSize(mip);
		dlg_assert(u64(data.size()) >= byteSize);

		auto address = this->offset(mip, layer);
		stream_->seek(address);
		stream_->read(data.data(), byteSize);
		return byteSize;
	}
};

ReadError loadDDS(std::unique_ptr<Read>&& stream, DDSReader& reader) {
	std::array<char, 4> identifier;
	if(!stream->readPartial(identifier)) {
		dlg_debug("DDS can't read identifier");
		return ReadError::unexpectedEnd;
	}

	constexpr auto ddsIdentifier = std::array<char, 4>{'D', 'D', 'S', ' '};
	if(identifier != ddsIdentifier) {
		// dlg_debug("DDS invalid identifier");
		// for(auto i = 0u; i < 4; ++i) {
		// 	dlg_debug("{}{} vs {}", std::hex,
		// 		(unsigned) identifier[i],
		// 		(unsigned) ddsIdentifier[i]);
		// }
		return ReadError::invalidType;
	}

	DDS_HEADER header;
	if(!stream->readPartial(header)) {
		dlg_debug("DDS can't read header");
		return ReadError::unexpectedEnd;
	}

	reader.size_.x = header.dwWidth;
	reader.size_.y = header.dwHeight;
	reader.size_.z = header.dwDepth;
	reader.layerCount_ = 1u;
	reader.mipCount_ = 1u;
	reader.cube_ = false;

	if (header.dwFlags & DDSD_MIPMAPCOUNT) {
		reader.mipCount_ = header.dwMipMapCount;
	}

	const auto isDx10 = std::memcmp(&header.ddspf.dwFourCC, "DX10", 4) ? 0 : 1;
	if (isDx10) {
		DDS_HEADER_DXT10 dxt10;
		if(!stream->readPartial(dxt10)) {
			dlg_debug("DDS can't read DXT10 header");
			return ReadError::unexpectedEnd;
		}

		reader.cube_ = (dxt10.miscFlag & D3D10_RESOURCE_MISC_TEXTURECUBE);
		reader.layerCount_ = std::max(dxt10.arraySize, 1u);

		if (dxt10.resourceDimension == D3D10_RESOURCE_DIMENSION_TEXTURE1D) {
			reader.size_.y = 1;
			reader.size_.z = 1;
		} else if (dxt10.resourceDimension == D3D10_RESOURCE_DIMENSION_TEXTURE2D) {
			reader.size_.z = 1;
		} else if (dxt10.resourceDimension == D3D10_RESOURCE_DIMENSION_TEXTURE3D) {
			dlg_assert(header.dwFlags & DDSD_DEPTH);
		} else {
			dlg_error("DDS: Unsupported dxt10.resourceDimension {}", int(dxt10.resourceDimension));
			return ReadError::invalidType;
		}

		if (dxt10.dxgiFormat >= sizeof(dxgiFormatMap) / sizeof(dxgiFormatMap[0])) {
			dlg_error("DDS: out-of-range format {}", int(dxt10.dxgiFormat));
			return ReadError::cantRepresent;
		}

		reader.format_ = static_cast<Format>(dxgiFormatMap[dxt10.dxgiFormat]);
		if (reader.format_ == Format::undefined) {
			dlg_error("DDS: unsupported format {}", int(dxt10.dxgiFormat));
			return ReadError::cantRepresent;
		}
	} else {
		// TODO https://learn.microsoft.com/en-us/windows/win32/direct3ddds/dx-graphics-dds-pguide#dds-file-layout
		dlg_error("DDS: TODO unsupported path, manual format");
		return ReadError::cantRepresent;
	}

	reader.dataBegin_ = stream->address();
	reader.stream_ = std::move(stream);
	return ReadError::none;
}

ReadError loadDDS(std::unique_ptr<Read>&& stream,
		std::unique_ptr<ImageProvider>& ret) {
	auto reader = std::make_unique<DDSReader>();
	auto res = loadDDS(std::move(stream), *reader);
	if(res == ReadError::none) {
		ret = std::move(reader);
	}

	return res;
}

} // namespace
