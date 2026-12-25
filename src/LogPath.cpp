// @file LogPath.cpp
// Реализация формирования пути к файлу лога.

#include "LogPath.h"

#include <memory>
#include <string>

#include <windows.h>
#include <shlobj.h>

namespace mylogger
{
namespace
{
constexpr wchar_t kFallbackUserName[] = L"user";
constexpr wchar_t kLogFileSuffix[] = L"_keylog.txt";

/// @brief Освобождает строку, выделенную SHGetKnownFolderPath, через CoTaskMemFree.
struct CoTaskMemDeleter
{
    /// @brief Освобождает память, если указатель не пуст.
    /// @param pointer Указатель на строку, выделенную CoTaskMemAlloc/SHGetKnownFolderPath.
    void operator()(wchar_t* pointer) const noexcept
    {
        if (pointer != nullptr)
        {
            CoTaskMemFree(pointer);
        }
    }
};

using CoTaskMemString = std::unique_ptr<wchar_t, CoTaskMemDeleter>;

bool isForbiddenUserNameChar(wchar_t ch)
{
    return ch == L'\\' || ch == L'/' || ch == L':' || ch == L'*' || ch == L'?'
        || ch == L'"' || ch == L'<' || ch == L'>' || ch == L'|';
}

bool isControlChar(wchar_t ch)
{
    return ch < 0x20 || ch == 0x7F;
}

bool getCurrentUserName(std::wstring& userName)
{
    DWORD size = 0;
    GetUserNameW(nullptr, &size);
    if (size == 0)
    {
        return false;
    }

    std::wstring buffer(size, L'\0');
    if (!GetUserNameW(&buffer[0], &size))
    {
        return false;
    }

    if (size > 0)
    {
        buffer.resize(static_cast<size_t>(size - 1));
    }
    if (buffer.empty())
    {
        return false;
    }

    userName = buffer;
    return true;
}
}

std::wstring sanitizeUserName(std::wstring_view userName)
{
    std::wstring result;
    result.reserve(userName.size());

    for (const wchar_t ch : userName)
    {
        if (isForbiddenUserNameChar(ch) || isControlChar(ch))
        {
            result.push_back(L'_');
        }
        else
        {
            result.push_back(ch);
        }
    }

    size_t first = 0;
    while (first < result.size() && (result[first] == L' ' || result[first] == L'.'))
    {
        ++first;
    }

    size_t last = result.size();
    while (last > first && (result[last - 1] == L' ' || result[last - 1] == L'.'))
    {
        --last;
    }

    result = result.substr(first, last - first);
    if (result.empty())
    {
        return kFallbackUserName;
    }

    return result;
}

std::wstring makeLogFileName(std::wstring_view userName)
{
    return sanitizeUserName(userName) + kLogFileSuffix;
}

LogPathResult buildLogPath(std::wstring_view documentsPath, std::wstring_view userName)
{
    LogPathResult result;
    if (documentsPath.empty())
    {
        result.status = LogPathStatus::DocumentsUnavailable;
        return result;
    }

    std::wstring path(documentsPath);
    if (path.back() != L'\\' && path.back() != L'/')
    {
        path.push_back(L'\\');
    }
    path += makeLogFileName(userName);

    result.path = std::move(path);
    return result;
}

LogPathResult getLogFilePath()
{
    PWSTR rawDocumentsPath = nullptr;
    const HRESULT hr = SHGetKnownFolderPath(FOLDERID_Documents, 0, nullptr, &rawDocumentsPath);
    const CoTaskMemString documentsHolder(rawDocumentsPath);

    if (FAILED(hr) || rawDocumentsPath == nullptr || rawDocumentsPath[0] == L'\0')
    {
        LogPathResult result;
        result.status = LogPathStatus::DocumentsUnavailable;
        result.errorCode = static_cast<unsigned long>(hr);
        return result;
    }

    std::wstring documentsPath(rawDocumentsPath);

    std::wstring userName;
    if (!getCurrentUserName(userName))
    {
        LogPathResult result;
        result.status = LogPathStatus::UserNameUnavailable;
        result.errorCode = static_cast<unsigned long>(GetLastError());
        return result;
    }

    return buildLogPath(documentsPath, userName);
}
}
