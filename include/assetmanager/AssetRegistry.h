// AssetRegistry.h: the asset registry object the engine reaches through one global pointer. Only the methods the
// free forwarding functions of the assetmanager unit call are declared.
#pragma once
#ifndef BFME2_ASSETREGISTRY_H
#define BFME2_ASSETREGISTRY_H

// The registry's case-insensitive name to key table.
class AssetNameTable
{
public:
	unsigned int nameToLowercaseKey(const char *name);	// 0x00620500
};

class AssetRegistry
{
public:
	bool Render_Obj_Exists_Impl(const char *name);	// 0x00621170
	void Begin(unsigned int tag);					// 0x00621480
	void Enable(int which);							// 0x0061FEE0
	void Disable(int which);						// 0x0061FF10
	unsigned char bfmeMarkXS(int which) const;		// 0x0061FF70
	int Find_Or_Create_Asset_Key(const char *name);	// 0x006205C0

	unsigned char m_unk0x00[0x1F8];
	AssetNameTable *m_nameKeys;						// +0x1F8
};

extern AssetRegistry *TheAssetRegistry;

#endif
