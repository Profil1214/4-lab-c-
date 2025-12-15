#include "Dictionary.h"
#include <iostream>
#include <iomanip>

/// <summary>
/// Конструктор по умолчанию
/// </summary>
Dictionary::Dictionary()
{
    _hashTable = new HashTable();
}

/// <summary>
/// Деструктор
/// </summary>
Dictionary::~Dictionary()
{
    delete _hashTable;
}

/// <summary>
/// Установить значение по ключу
/// </summary>
/// <param name="key">Ключ</param>
/// <param name="value">Значение</param>
/// <returns>true если успешно, false если ключ уже существует</returns>
bool Dictionary::SetValue(const std::string& key, const std::string& value)
{
    std::string temp;
    if (_hashTable->Find(key, temp))
    {
        return false;
    }
    return _hashTable->Insert(key, value);
}

/// <summary>
/// Получить значение по ключу
/// </summary>
/// <param name="key">Ключ</param>
/// <param name="value">Ссылка для сохранения значения</param>
/// <returns>true если ключ найден, false в противном случае</returns>
bool Dictionary::GetValue(const std::string& key, std::string& value) const
{
    return _hashTable->Find(key, value);
}

/// <summary>
/// Удалить пару "ключ-значение"
/// </summary>
/// <param name="key">Ключ для удаления</param>
/// <returns>true если удаление успешно, false если ключ не найден</returns>
bool Dictionary::RemoveKeyValue(const std::string& key)
{
    return _hashTable->Remove(key);
}

/// <summary>
/// Проверить наличие ключа в словаре
/// </summary>
/// <param name="key">Ключ для проверки</param>
/// <returns>true если ключ существует, false в противном случае</returns>
bool Dictionary::HasKey(const std::string& key) const
{
    std::string temp;
    return _hashTable->Find(key, temp);
}

/// <summary>
/// Получить количество элементов в словаре
/// </summary>
/// <returns>Количество элементов</returns>
int Dictionary::GetSize() const
{
    return _hashTable->GetSize();
}

/// <summary>
/// Очистить словарь
/// </summary>
void Dictionary::Clear()
{
    _hashTable->Clear();
}

/// <summary>
/// Получить указатель на внутреннюю хеш-таблицу
/// </summary>
/// <returns>Константный указатель на хеш-таблицу</returns>
const HashTable* Dictionary::GetHashTable() const
{
    return _hashTable;
}

/// <summary>
/// Получить все пары ключ-значение из словаря
/// </summary>
/// <param name="pairs">Вектор для сохранения пар</param>
void Dictionary::GetAllPairs(std::vector<std::pair<std::string, std::string>>& pairs) const
{
    _hashTable->GetAllPairs(pairs);
}