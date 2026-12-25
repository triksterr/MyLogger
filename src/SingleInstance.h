// @file SingleInstance.h
// Защита от запуска второго экземпляра приложения через локальный именованный мьютекс.

#pragma once

#include <string>

#include <windows.h>

namespace mylogger
{
/// @brief Статус захвата именованного мьютекса.
enum class SingleInstanceStatus
{
    Acquired,
    AlreadyRunning,
    Failed
};

/// @brief Результат попытки захвата именованного мьютекса.
struct SingleInstanceResult
{
    SingleInstanceStatus status = SingleInstanceStatus::Acquired;  // Итог захвата.
    unsigned long errorCode = 0;                                   // Код ошибки WinAPI (для Failed).

    /// @brief Проверяет успешный захват мьютекса.
    /// @return true, если мьютекс захвачен этим экземпляром.
    bool isAcquired() const noexcept
    {
        return status == SingleInstanceStatus::Acquired;
    }
};

/// @brief Обеспечивает единственность экземпляра приложения.
class SingleInstance
{
public:
    SingleInstance() = default;
    ~SingleInstance();

    SingleInstance(const SingleInstance&) = delete;
    SingleInstance& operator=(const SingleInstance&) = delete;

    /// @brief Пытается захватить локальный именованный мьютекс.
    /// @param name Имя экземпляра (без префикса `Local\`; при наличии префикса используется как есть).
    /// @return Результат: Acquired — захвачено, AlreadyRunning — уже запущен другой экземпляр,
    ///         Failed — ошибка создания мьютекса (с кодом в errorCode).
    SingleInstanceResult acquire(const std::wstring& name);

    /// @brief Освобождает мьютекс (идемпотентно).
    void release() noexcept;

    /// @brief Проверяет, захвачен ли мьютекс этим объектом.
    /// @return true, если мьютекс захвачен.
    bool isAcquired() const noexcept;

    /// @brief Формирует полное имя мьютекса с префиксом `Local\`.
    /// @param name Имя экземпляра без префикса.
    /// @return Полное имя мьютекса.
    static std::wstring makeMutexName(const std::wstring& name);

private:
    HANDLE m_mutex = nullptr;  // Хэндл именованного мьютекса.
};
}
