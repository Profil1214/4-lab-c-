#include "HashTable.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

// Инициализация статических констант
const int HashTable::DefaultCapacity = 16; 
const double HashTable::LoadFactorThreshold = 0.7;

// Таблица перестановок для метода Пирсона
static const unsigned char PEARSON_TABLE[256] = {
    98, 6, 85, 150, 36, 23, 112, 164, 135, 207, 169, 5, 26, 64, 165, 219,
    61, 20, 68, 89, 130, 63, 52, 102, 24, 229, 132, 245, 80, 216, 195, 115,
    90, 168, 156, 203, 177, 120, 2, 190, 188, 7, 100, 185, 174, 243, 162, 10,
    237, 18, 253, 225, 8, 208, 172, 244, 255, 126, 101, 79, 145, 235, 228, 121,
    123, 251, 67, 250, 161, 0, 107, 97, 241, 111, 181, 82, 249, 33, 69, 55,
    59, 153, 29, 9, 213, 167, 84, 93, 30, 46, 94, 75, 151, 114, 73, 222,
    197, 96, 210, 45, 16, 227, 248, 202, 51, 152, 252, 125, 81, 206, 215, 186,
    39, 158, 178, 187, 131, 136, 1, 49, 50, 17, 141, 91, 47, 129, 60, 99,
    154, 35, 86, 171, 105, 34, 38, 200, 147, 58, 77, 118, 173, 246, 76, 254,
    133, 232, 196, 144, 198, 124, 53, 4, 108, 74, 223, 234, 134, 230, 157, 139,
    189, 205, 199, 128, 176, 19, 211, 236, 127, 192, 231, 70, 233, 88, 146, 44,
    183, 201, 22, 83, 13, 214, 116, 109, 159, 32, 95, 226, 140, 220, 57, 12,
    221, 31, 209, 182, 143, 92, 149, 184, 148, 62, 113, 65, 37, 27, 106, 166,
    3, 14, 204, 72, 21, 41, 56, 66, 28, 193, 40, 217, 25, 54, 179, 117,
    238, 87, 240, 155, 180, 170, 242, 212, 191, 163, 78, 218, 137, 194, 175, 110,
    43, 119, 224, 71, 122, 142, 42, 160, 104, 48, 247, 103, 15, 11, 138, 239
};

/// <summary>
/// Конструктор по умолчанию
/// </summary>
HashTable::HashTable() : _capacity(DefaultCapacity), _size(0)
{
    _buckets = new KeyValuePair * [_capacity]();
    if (_buckets == nullptr)
    {
        throw std::bad_alloc();
    }
}

/// <summary>
/// Конструктор с заданной начальной вместимостью
/// </summary>
/// <param name="initialCapacity">Начальная вместимость таблицы</param>
HashTable::HashTable(int initialCapacity) : _capacity(initialCapacity > 0 ? initialCapacity : DefaultCapacity), _size(0)
{
    if (_capacity <= 0)
    {
        throw std::invalid_argument("Вместимость должна быть положительным числом");
    }

    _buckets = new KeyValuePair * [_capacity]();
    if (_buckets == nullptr)
    {
        throw std::bad_alloc();
    }
}

/// <summary>
/// Деструктор
/// </summary>
HashTable::~HashTable()
{
    Clear();
    delete[] _buckets;
}

/// <summary>
/// Вычисляет хеш-значение для ключа
/// </summary>
/// <param name="key">Ключ для хеширования</param>
/// <returns>Индекс в массиве</returns>
int HashTable::HashFunction(const std::string& key) const
{
    if (key.empty())
    {
        return 0;
    }

    unsigned char hash = 0;
    for (char c : key)
    {
        hash = PEARSON_TABLE[hash ^ static_cast<unsigned char>(c)];
    }
    return static_cast<int>(hash) % _capacity;
}

/// <summary>
/// Получить текущее количество элементов
/// </summary>
/// <returns>Количество элементов</returns>
int HashTable::GetSize() const
{
    return _size;
}

/// <summary>
/// Получить текущую вместимость таблицы
/// </summary>
/// <returns>Вместимость таблицы</returns>
int HashTable::GetCapacity() const
{
    return _capacity;
}

/// <summary>
/// Получить текущий коэффициент заполнения
/// </summary>
/// <returns>Коэффициент заполнения</returns>
double HashTable::GetLoadFactor() const
{
    return static_cast<double>(_size) / _capacity;
}

/// <summary>
/// Вставить пару "ключ-значение" в таблицу
/// </summary>
/// <param name="key">Ключ</param>
/// <param name="value">Значение</param>
/// <returns>true если успешно, false в случае ошибки</returns>
bool HashTable::Insert(const std::string& key, const std::string& value)
{
    if (key.empty())
    {
        return false;
    }

    if (GetLoadFactor() > LoadFactorThreshold)
    {
        if (Resize(_capacity * 2) == false)
        {
            return false;
        }
    }

    int index = HashFunction(key);
    KeyValuePair* newPair = new KeyValuePair(key, value);

    if (newPair == nullptr)
    {
        return false;
    }

    // Метод цепочек: добавляем в начало списка
    newPair->SetNext(_buckets[index]);
    _buckets[index] = newPair;
    _size++;
    return true;
}

/// <summary>
/// Найти значение по ключу
/// </summary>
/// <param name="key">Ключ для поиска</param>
/// <param name="value">Ссылка для сохранения найденного значения</param>
/// <returns>true если ключ найден, false в противном случае</returns>
bool HashTable::Find(const std::string& key, std::string& value) const
{
    if (key.empty())
    {
        return false;
    }

    int index = HashFunction(key);
    KeyValuePair* current = _buckets[index];

    while (current != nullptr)
    {
        if (current->GetKey() == key)
        {
            value = current->GetValue();
            return true;
        }
        current = current->GetNext();
    }
    return false;
}

/// <summary>
/// Удалить пару "ключ-значение" по ключу
/// </summary>
/// <param name="key">Ключ для удаления</param>
/// <returns>true если удаление успешно, false если ключ не найден</returns>
bool HashTable::Remove(const std::string& key)
{
    if (key.empty())
    {
        return false;
    }

    int index = HashFunction(key);
    KeyValuePair* current = _buckets[index];
    KeyValuePair* prev = nullptr;

    while (current != nullptr)
    {
        if (current->GetKey() == key)
        {
            if (prev == nullptr)
            {
                _buckets[index] = current->GetNext();
            }
            else
            {
                prev->SetNext(current->GetNext());
            }
            delete current;
            _size--;
            return true;
        }
        prev = current;
        current = current->GetNext();
    }
    return false;
}

/// <summary>
/// Очистить таблицу
/// </summary>
void HashTable::Clear()
{
    for (int i = 0; i < _capacity; i++)
    {
        KeyValuePair* current = _buckets[i];
        while (current != nullptr)
        {
            KeyValuePair* next = current->GetNext();
            delete current;
            current = next;
        }
        _buckets[i] = nullptr;
    }
    _size = 0;
}

/// <summary>
/// Изменяет размер таблицы
/// </summary>
/// <param name="newCapacity">Новая вместимость</param>
/// <returns>true если успешно, false в случае ошибки</returns>
bool HashTable::Resize(int newCapacity)
{
    if (newCapacity <= _capacity)
    {
        return false;
    }

    KeyValuePair** newBuckets = new KeyValuePair * [newCapacity]();
    if (newBuckets == nullptr)
    {
        return false;
    }

    int oldCapacity = _capacity;
    KeyValuePair** oldBuckets = _buckets;

    _capacity = newCapacity;
    _buckets = newBuckets;
    _size = 0;

    // Перехеширование всех элементов
    for (int i = 0; i < oldCapacity; i++)
    {
        KeyValuePair* current = oldBuckets[i];
        while (current != nullptr)
        {
            KeyValuePair* next = current->GetNext();

            // Вставляем в новую таблицу
            int newIndex = HashFunction(current->GetKey());
            current->SetNext(_buckets[newIndex]);
            _buckets[newIndex] = current;
            _size++;

            current = next;
        }
    }

    delete[] oldBuckets;
    return true;
}

/// <summary>
/// Получить состояние ячейки таблицы для отображения
/// </summary>
/// <param name="index">Индекс ячейки</param>
/// <param name="result">Строка для сохранения результата</param>
void HashTable::GetBucketState(int index, std::string& result) const
{
    if (index < 0 || index >= _capacity)
    {
        result = "НЕДОПУСТИМЫЙ ИНДЕКС";
        return;
    }

    KeyValuePair* current = _buckets[index];
    if (current == nullptr)
    {
        result = "ПУСТО";
        return;
    }

    bool first = true;
    while (current != nullptr)
    {
        if (!first) result += ", ";
        result += "{" + current->GetKey() + ":" + current->GetValue() + "}";
        current = current->GetNext();
        first = false;
    }
}

/// <summary>
/// Получить все пары ключ-значение из таблицы
/// </summary>
/// <param name="pairs">Вектор для сохранения пар</param>
void HashTable::GetAllPairs(std::vector<std::pair<std::string, std::string>>& pairs) const
{
    pairs.clear();

    for (int i = 0; i < _capacity; i++)
    {
        KeyValuePair* current = _buckets[i];
        while (current != nullptr)
        {
            pairs.push_back(std::make_pair(current->GetKey(), current->GetValue()));
            current = current->GetNext();
        }
    }
}