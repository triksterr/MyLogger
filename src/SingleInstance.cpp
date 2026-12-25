// @file SingleInstance.cpp
// Реализация защиты от запуска второго экземпляра приложения.

#include "SingleInstance.h"

#include <string>

#include <windows.h>

namespace mylogger
{
namespace
{
constexpr wchar_t kLocalPrefix[] = L"Local\\";
constexpr wchar_t kGlobalPrefix[] = L"Global\\";
}

SingleInstance::~SingleInstance()
{
    release();
}

SingleInstanceResult SingleInstance::acquire(const std::wstring& name)
{
    SingleInstanceResult result;
    if (m_mutex != nullptr)
    {
        result.status = SingleInstanceStatus::Acquired;
        return result;
    }

    const std::wstring fullName = makeMutexName(name);
    SetLastError(0);
    HANDLE mutex = CreateMutexW(nullptr, FALSE, fullName.c_str());
    if (mutex == nullptr)
    {
        result.status = SingleInstanceStatus::Failed;
        result.errorCode = static_cast<unsigned long>(GetLastError());
        return result;
    }

    const DWORD lastError = GetLastError();
    if (lastError == ERROR_ALREADY_EXISTS)
    {
        CloseHandle(mutex);
        result.status = SingleInstanceStatus::AlreadyRunning;
        return result;
    }

    m_mutex = mutex;
    result.status = SingleInstanceStatus::Acquired;
    return result;
}

void SingleInstance::release() noexcept
{
    if (m_mutex != nullptr)
    {
        CloseHandle(m_mutex);
        m_mutex = nullptr;
    }
}

bool SingleInstance::isAcquired() const noexcept
{
    return m_mutex != nullptr;
}

std::wstring SingleInstance::makeMutexName(const std::wstring& name)
{
    if (name.rfind(kLocalPrefix, 0) == 0 || name.rfind(kGlobalPrefix, 0) == 0)
    {
        return name;
    }

    return kLocalPrefix + name;
}
}
