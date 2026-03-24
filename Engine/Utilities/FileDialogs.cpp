#include "Utilities/FileDialogs.h"

#ifdef _WIN32
#include <Windows.h>
#include <commdlg.h>
#endif

namespace Colossus
{
    std::filesystem::path FileDialogs::OpenFile(const char* filter)
    {
#ifdef _WIN32
        char filename[MAX_PATH] = {};

        OPENFILENAMEA openFileName {};
        openFileName.lStructSize = sizeof(OPENFILENAMEA);
        openFileName.hwndOwner = nullptr;
        openFileName.lpstrFile = filename;
        openFileName.nMaxFile = sizeof(filename);
        openFileName.lpstrFilter = filter;
        openFileName.nFilterIndex = 1;
        openFileName.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

        if (GetOpenFileNameA(&openFileName) == TRUE)
        {
            return openFileName.lpstrFile;
        }
#endif
        return {};
    }

    std::filesystem::path FileDialogs::SaveFile(const char* filter)
    {
#ifdef _WIN32
        char filename[MAX_PATH] = {};

        OPENFILENAMEA saveFileName {};
        saveFileName.lStructSize = sizeof(OPENFILENAMEA);
        saveFileName.hwndOwner = nullptr;
        saveFileName.lpstrFile = filename;
        saveFileName.nMaxFile = sizeof(filename);
        saveFileName.lpstrFilter = filter;
        saveFileName.nFilterIndex = 1;
        saveFileName.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR;

        if (GetSaveFileNameA(&saveFileName) == TRUE)
        {
            return saveFileName.lpstrFile;
        }
#endif
        return {};
    }
}
