#pragma once
#include "Dictionary.h"

/// <summary>
/// Класс для ввода-вывода и взаимодействия с пользователем
/// </summary>
class IODictionary
{
private:
    Dictionary* _dictionary;    

    /// <summary>
    /// Отобразить состояние хеш-таблицы
    /// </summary>
    void DisplayHashTableState() const;

public:
    /// <summary>
    /// Конструктор по умолчанию
    /// </summary>
    IODictionary();

    /// <summary>
    /// Деструктор
    /// </summary>
    ~IODictionary();

    /// <summary>
    /// Запустить главный цикл программы
    /// </summary>
    void Run();

private:
    /// <summary>
    /// Показать главное меню
    /// </summary>
    void ShowMenu() const;

    /// <summary>
    /// Добавить пару "ключ-значение"
    /// </summary>
    void AddKeyValue();

    /// <summary>
    /// Удалить пару по ключу
    /// </summary>
    void RemoveByKey();

    /// <summary>
    /// Найти значение по ключу
    /// </summary>
    void FindValueByKey();

    /// <summary>
    /// Отобразить текущее состояние
    /// </summary>
    void DisplayCurrentState() const;

    /// <summary>
    /// Очистить словарь
    /// </summary>
    void ClearDictionary();
};