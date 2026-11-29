// 0x00116600 stores the interface pointer and takes a COM reference.
// Get_Description 0x00116620 calls the Direct3D 9 surface's byte slot 0x30.
#pragma once

struct IDirect3DSurface9;

class SurfaceClass
{
public:
	struct SurfaceDescription
	{
		unsigned Format;	// Direct3D format token
		unsigned Width;
		unsigned Height;
	};

	SurfaceClass() : m_surface(0) {}	// the trivial constructor 0x00326BE6 is shared with other one-pointer classes
	explicit SurfaceClass(IDirect3DSurface9 *surface);
	SurfaceClass(const SurfaceClass &other);
	~SurfaceClass();
	SurfaceClass &operator=(const SurfaceClass &other);

	void Get_Description(SurfaceDescription &description);
	void TintSurface(float red, float green, float blue);	// 0x00116990
	IDirect3DSurface9 *Peek_D3D_Surface() const { return m_surface; }

private:
	IDirect3DSurface9 *m_surface;
};

typedef char SurfaceClassSize[(sizeof(SurfaceClass) == 4) ? 1 : -1];
