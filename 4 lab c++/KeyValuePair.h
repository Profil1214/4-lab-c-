#pragma once
#include <string>

/// <summary>
/// Структура, представляющая пару "ключ-значение" для хеш-таблицы
/// </summary>
struct KeyValuePair
{
private:
    std::string _key;    
    std::string _value;    
    KeyValuePair* _next;   

public:
    /// <summary>
    /// Конструктор пары "ключ-значение"
    /// </summary>
    /// <param name="key">Ключ</param>
    /// <param name="value">Значение</param>
    KeyValuePair(const std::string& key, const std::string& value);

    /// <summary>
    /// Получить ключ
    /// </summary>
    /// <returns>Ключ</returns>
    std::string GetKey() const;

    /// <summary>
    /// Получить значение
    /// </summary>
    /// <returns>Значение</returns>
    std::string GetValue() const;

    /// <summary>
    /// Установить новое значение
    /// </summary>
    /// <param name="value">Новое значение</param>
    void SetValue(const std::string& value);

    /// <summary>
    /// Получить следующий элемент в цепочке
    /// </summary>
    /// <returns>Указатель на следующий элемент</returns>
    KeyValuePair* GetNext() const;

    /// <summary>
    /// Установить следующий элемент в цепочке
    /// </summary>
    /// <param name="next">Указатель на следующий элемент</param>
    void SetNext(KeyValuePair* next);
};