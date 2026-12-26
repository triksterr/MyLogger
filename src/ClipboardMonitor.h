// @file ClipboardMonitor.h
// Событийный монитор буфера обмена и дедупликация последних буферных блоков.

#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>
#include <string_view>
#include <vector>

#include <windows.h>

#include "LogWriter.h"

namespace mylogger
{
/// @brief Нормализует переводы строк (LF/CRLF/CR) в CRLF для текста UTF-16.
/// @param text Исходный текст.
/// @return Текст с переводами строк CRLF.
std::wstring normalizeClipboardLineEndings(std::wstring_view text);

/// @brief Формирует текст блока буфера для списка файлов.
/// @param filePaths Полные пути скопированных файлов.
/// @return Строки `[file] <полный путь>`, разделённые CRLF, либо пустая строка.
std::wstring formatClipboardFileList(const std::vector<std::wstring>& filePaths);

/// @brief Преобразует ANSI-текст CF_TEXT в Unicode (CP_ACP).
/// @param text ANSI-текст из буфера обмена.
/// @return Строка UTF-16 либо пустая строка при ошибке/пустом входе.
std::wstring decodeClipboardAnsiText(std::string_view text);

/// @brief Проверяет, исключён ли буфер по значению формата CanIncludeInClipboardHistory.
/// @param value Значение формата CanIncludeInClipboardHistory.
/// @return true, если значение равно 0 (содержимое нужно исключить из логирования).
bool isClipboardExcludedByHistoryFlag(std::uint32_t value) noexcept;

/// @brief Кольцевая история последних буферных блоков для дедупликации.
class ClipboardDeduplicator
{
public:
    /// @brief Конструктор.
    /// @param maxEntries Максимальное число запоминаемых блоков (по умолчанию 10).
    explicit ClipboardDeduplicator(std::size_t maxEntries = 10);

    /// @brief Проверяет, совпадает ли текст с одним из последних блоков.
    /// @param text Текст блока (переводы строк нормализуются к CRLF).
    /// @return true, если текст уже есть в истории.
    bool contains(std::wstring_view text) const;

    /// @brief Добавляет текст в историю (с вытеснением самого старого блока).
    /// @param text Текст блока (переводы строк нормализуются к CRLF).
    void remember(std::wstring_view text);

    /// @brief Очищает историю.
    void clear();

    /// @brief Возвращает число сохранённых блоков.
    /// @return Текущий размер истории.
    std::size_t size() const noexcept;

private:
    std::size_t m_maxEntries = 10;      // Максимальное число запоминаемых блоков.
    std::deque<std::wstring> m_recent;  // Последние принятые блоки (нормализованные).
};

/// @brief Событийный монитор буфера обмена на AddClipboardFormatListener.
class ClipboardMonitor
{
public:
    /// @brief Конструктор.
    /// @param writer Поток-писатель, получающий буферные события.
    /// @param maxEntries Размер окна дедупликации (по умолчанию 10).
    /// @param secretProtectionEnabled Учитывать форматы исключения буфера (по умолчанию true).
    explicit ClipboardMonitor(
        LogWriter& writer,
        std::size_t maxEntries = 10,
        bool secretProtectionEnabled = true);
    ~ClipboardMonitor();

    ClipboardMonitor(const ClipboardMonitor&) = delete;
    ClipboardMonitor& operator=(const ClipboardMonitor&) = delete;

    /// @brief Подключает монитор к скрытому top-level окну (AddClipboardFormatListener).
    /// @param window Хэндл скрытого окна.
    /// @return true при успешном подключении.
    bool start(HWND window);

    /// @brief Отключает монитор от окна (идемпотентно).
    void stop();

    /// @brief Проверяет, подключён ли монитор.
    /// @return true, если монитор слушает буфер обмена.
    bool isListening() const noexcept;

    /// @brief Обрабатывает WM_CLIPBOARDUPDATE: читает буфер, фильтрует и отправляет писателю.
    /// @return true, если событие буфера поставлено в очередь писателя.
    bool handleClipboardUpdate();

private:
    /// @brief Читает текущее текстовое/файловое содержимое буфера и отправляет его писателю.
    /// @return true, если событие поставлено в очередь писателя.
    bool processClipboardChange();

    LogWriter& m_writer;          // Поток-писатель (не владеет).
    HWND m_window = nullptr;      // Скрытое окно-владелец слушателя.
    bool m_isListening = false;   // Признак активного слушателя.
    bool m_secretProtectionEnabled = true; // Учитывать форматы исключения буфера.
    ClipboardDeduplicator m_dedup; // История последних буферных блоков.
};
}
