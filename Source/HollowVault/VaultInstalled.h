#pragma once
#include "Misc/PackageName.h"
#include "Misc/Paths.h"

// Load an asset that Git leaves out. The packaged game warns about a missing file even when asked not to.
template <class T> T* Installed(const FString& Package)
{
	return FPackageName::DoesPackageExist(Package)
	           ? LoadObject<T>(nullptr, *(Package + TEXT(".") + FPaths::GetBaseFilename(Package)))
	           : nullptr;
}
