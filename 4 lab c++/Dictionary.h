#pragma once
#include "HashTable.h"
#include <string>
#include <vector>

/// <summary>
/// Класс, реализующий словарь на основе хеш-таблицы
/// </summary>
class Dictionary
{
private:
    HashTable* _hashTable;    ///< Указатель на внутреннюю хеш-таблицу

public:
    /// <summary>
    /// Конструктор по умолчанию
    /// </summary>
    Dictionary();

    /// <summary>
    /// Деструктор
    /// </summary>
    ~Dictionary();

    /// <summary>
    /// Установить значение по ключу
    /// </summary>
    /// <param name="key">Ключ</param>
    /// <param name="value">Значение</param>
    /// <returns>true если успешно, false если ключ уже существует</returns>
    bool SetValue(const std::string& key, const std::string& value);

    /// <summary>
    /// Получить значение по ключу
    /// </summary>
    /// <param name="key">Ключ</param>
    /// <param name="value">Ссылка для сохранения значения</param>
    /// <returns>true если ключ найден, false в противном случае</returns>
    bool GetValue(const std::string& key, std::string& value) const;

    /// <summary>
    /// Удалить пару "ключ-значение"
    /// </summary>
    /// <param name="key">Ключ для удаления</param>
    /// <returns>true если удаление успешно, false если ключ не найден</returns>
    bool RemoveKeyValue(const std::string& key);

    /// <summary>
    /// Проверить наличие ключа в словаре
    /// </summary>
    /// <param name="key">Ключ для проверки</param>
    /// <returns>true если ключ существует, false в противном случае</returns>
    bool HasKey(const std::string& key) const;

    /// <summary>
    /// Получить количество элементов в словаре
    /// </summary>
    /// <returns>Количество элементов</returns>
    int GetSize() const;

    /// <summary>
    /// Очистить словарь
    /// </summary>
    void Clear();

    /// <summary>
    /// Получить указатель на внутреннюю хеш-таблицу
    /// </summary>
    /// <returns>Константный указатель на хеш-таблицу</returns>
    const HashTable* GetHashTable() const;

    /// <summary>
    /// Получить все пары ключ-значение из словаря
    /// </summary>
    /// <param name="pairs">Вектор для сохранения пар</param>
    void GetAllPairs(std::vector<std::pair<std::string, std::string>>& pairs) const;
};