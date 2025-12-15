#pragma once
#include "KeyValuePair.h"
#include <vector>
#include <string>

/// <summary>
/// Класс, реализующий хеш-таблицу с методом цепочек
/// </summary>
class HashTable
{
private:
    static const int DefaultCapacity;        
    static const double LoadFactorThreshold;     

    KeyValuePair** _buckets;   ///< Массив указателей на цепочки пар "ключ-значение"
    int _capacity;             ///< Текущая вместимость таблицы
    int _size;                 ///< Текущее количество элементов в таблице

    /// <summary>
    /// Вычисляет хеш-значение для ключа
    /// </summary>
    /// <param name="key">Ключ для хеширования</param>
    /// <returns>Индекс в массиве</returns>
    int HashFunction(const std::string& key) const;

    /// <summary>
    /// Изменяет размер таблицы
    /// </summary>
    /// <param name="newCapacity">Новая вместимость</param>
    /// <returns>true если успешно, false в случае ошибки</returns>
    bool Resize(int newCapacity);

public:
    /// <summary>
    /// Конструктор по умолчанию
    /// </summary>
    HashTable();

    /// <summary>
    /// Конструктор с заданной начальной вместимостью
    /// </summary>
    /// <param name="initialCapacity">Начальная вместимость таблицы</param>
    HashTable(int initialCapacity);

    /// <summary>
    /// Деструктор
    /// </summary>
    ~HashTable();

    /// <summary>
    /// Получить текущее количество элементов
    /// </summary>
    /// <returns>Количество элементов</returns>
    int GetSize() const;

    /// <summary>
    /// Получить текущую вместимость таблицы
    /// </summary>
    /// <returns>Вместимость таблицы</returns>
    int GetCapacity() const;

    /// <summary>
    /// Получить текущий коэффициент заполнения
    /// </summary>
    /// <returns>Коэффициент заполнения</returns>
    double GetLoadFactor() const;

    /// <summary>
    /// Вставить пару "ключ-значение" в таблицу
    /// </summary>
    /// <param name="key">Ключ</param>
    /// <param name="value">Значение</param>
    /// <returns>true если успешно, false в случае ошибки</returns>
    bool Insert(const std::string& key, const std::string& value);

    /// <summary>
    /// Найти значение по ключу
    /// </summary>
    /// <param name="key">Ключ для поиска</param>
    /// <param name="value">Ссылка для сохранения найденного значения</param>
    /// <returns>true если ключ найден, false в противном случае</returns>
    bool Find(const std::string& key, std::string& value) const;

    /// <summary>
    /// Удалить пару "ключ-значение" по ключу
    /// </summary>
    /// <param name="key">Ключ для удаления</param>
    /// <returns>true если удаление успешно, false если ключ не найден</returns>
    bool Remove(const std::string& key);

    /// <summary>
    /// Очистить таблицу
    /// </summary>
    void Clear();

    /// <summary>
    /// Получить состояние ячейки таблицы для отображения
    /// </summary>
    /// <param name="index">Индекс ячейки</param>
    /// <param name="result">Строка для сохранения результата</param>
    void GetBucketState(int index, std::string& result) const;

    /// <summary>
    /// Получить все пары ключ-значение из таблицы
    /// </summary>
    /// <param name="pairs">Вектор для сохранения пар</param>
    void GetAllPairs(std::vector<std::pair<std::string, std::string>>& pairs) const;
};