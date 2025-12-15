#include "KeyValuePair.h"

/// <summary>
/// Конструктор пары "ключ-значение"
/// </summary>
/// <param name="key">Ключ</param>
/// <param name="value">Значение</param>
KeyValuePair::KeyValuePair(const std::string& key, const std::string& value)
    : _key(key), _value(value), _next(nullptr)
{
}

/// <summary>
/// Получить ключ
/// </summary>
/// <returns>Ключ</returns>
std::string KeyValuePair::GetKey() const
{
    return _key;
}

/// <summary>
/// Получить значение
/// </summary>
/// <returns>Значение</returns>
std::string KeyValuePair::GetValue() const
{
    return _value;
}

/// <summary>
/// Установить новое значение
/// </summary>
/// <param name="value">Новое значение</param>
void KeyValuePair::SetValue(const std::string& value)
{
    _value = value;
}

/// <summary>
/// Получить следующий элемент в цепочке
/// </summary>
/// <returns>Указатель на следующий элемент</returns>
KeyValuePair* KeyValuePair::GetNext() const
{
    return _next;
}

/// <summary>
/// Установить следующий элемент в цепочке
/// </summary>
/// <param name="next">Указатель на следующий элемент</param>
void KeyValuePair::SetNext(KeyValuePair* next)
{
    _next = next;
}