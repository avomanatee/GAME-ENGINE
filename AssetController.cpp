#include "AssetController.h"
#include "FileController.h"


StackAllocator* AssetController::Stack = nullptr;

AssetController::AssetController()
{

}

void AssetController::Initialize(int _stackSize)
{

	Stack = new StackAllocator();
	AssetController::Stack->AllocateStack(_stackSize);
	Asset::Pool = new ObjectPool<Asset>();
}

AssetController::~AssetController()
{
	Clear();
}

void AssetController::Clear()
{
	for (auto const& x : m_assets)
	{
		Asset::Pool->ReleaseResource(x.second);
	}
	if (Asset::Pool != nullptr)
	{
		delete Asset::Pool;
		Asset::Pool = nullptr;
	}
	Stack->ClearMemory();
	m_assets.clear();
}

Asset* AssetController::GetAsset(string _guid)
{
	//If asset loaded
	if (m_assets.count(_guid) != 0)
	{
		return m_assets[_guid];
	}

	//else load asset
	Asset* asset = Asset::Pool->GetResource();
	asset->SetGUID(_guid);
	asset->SetDataSize(FileController::Instance().GetFileSize(_guid));
	asset->SetData(Stack->GetMemory(asset->GetDataSize()));
	FileController::Instance().ReadFile(_guid, asset->GetData(), asset->GetDataSize()); //very important that i READ the file to be loaded so that it can be accessed.

	m_assets[_guid] = asset;
	return asset;
}
