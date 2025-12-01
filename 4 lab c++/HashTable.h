#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <string>
#include <vector>

const int grouseFactor = 2;

//! \brief Структура узла для метода цепочек
struct Node
{
    std::string Key;
    std::string Value;
    Node* Next;

    //! \brief Создает узел с ключом и значением
    //! \param k Ключ
    //! \param v Значение
    Node(const std::string& k, const std::string& v);
};

//! \brief Хеш-таблица с методом цепочек
class ChainingHashTable
{
private:
    std::vector<Node*> table;
    int capacity;
    int size;
    const double LoadFactor = 0.7;

    //! \brief Вычисляет хеш от строкового ключа методом Пирсона
    //! \param key Строка-ключ, для которой вычисляется хеш
    //! \return Хеш в виде int
    int PearsonHash(const std::string& key);

    //! \brief Разрешает коллизии методом цепочек
    //! \param head Голова цепочки
    //! \param key Ключ для добавления
    //! \param value Значение для добавления
    //! \param inserted Флаг успешности вставки
    //! \return Новая голова цепочки
    Node* ResolveCollision(Node* head, const std::string& key, const std::string& value, bool& inserted);

    //! \brief Перехеширует таблицу при достижении коэффициента заполнения
    void Rehash();

public:
    //! \brief Конструктор хеш-таблицы
    //! \param initialCapacity Начальная вместимость таблицы
    ChainingHashTable(int initialCapacity = 8);

    //! \brief Деструктор хеш-таблицы
    ~ChainingHashTable();

    //! \brief Вставляет пару "ключ-значение" в хеш-таблицу
    //! \param key Ключ для вставки
    //! \param value Значение для вставки
    //! \return true, если вставка прошла успешно; false, если ключ уже существует
    bool Insert(const std::string& key, const std::string& value);

    //! \brief Удаляет пару "ключ-значение" по ключу из хеш-таблицы
    //! \param key Ключ, который нужно удалить
    //! \return true, если ключ был найден и удалён; false в противном случае
    bool Remove(const std::string& key);

    //! \brief Ищет значение по ключу в хеш-таблице
    //! \param key Ключ, по которому ищется значение
    //! \return Найденное значение или пустая строка если не найдено
    std::string Search(const std::string& key);

    //! \brief Выводит состояние хеш-таблицы
    void Display() const;
};

//! \brief Хеш-таблица с открытой адресацией и двойным хешированием
class OpenAddressingHashTable
{
private:
    //! \brief Структура ячейки для открытой адресации
    struct Slot {
        std::string key;
        std::string value;
        bool occupied;
        bool deleted;

        //! \brief Создает пустую ячейку
        Slot() : occupied(false), deleted(false) {}
    };

    std::vector<Slot> table;
    int capacity;
    int size;
    const double LoadFactor = 0.7;

    //! \brief Вычисляет хеш от строкового ключа методом Пирсона
    //! \param key Строка-ключ, для которой вычисляется хеш
    //! \return Хеш в виде int
    int PearsonHash(const std::string& key);

    //! \brief Вычисляет вторую хеш-функцию для двойного хеширования
    //! \param key Строка-ключ, для которой вычисляется хеш
    //! \return Вторая хеш-функция в виде int
    int SecondHash(const std::string& key);

    //! \brief Вычисляет итоговый индекс методом двойного хеширования
    //! \param key Ключ
    //! \param attempt Номер попытки
    //! \return Индекс в таблице
    int DoubleHash(const std::string& key, int attempt);

    //! \brief Перехеширует таблицу при достижении коэффициента заполнения
    void Rehash();

public:
    //! \brief Конструктор хеш-таблицы
    //! \param initialCapacity Начальная вместимость таблицы
    OpenAddressingHashTable(int initialCapacity = 8);

    //! \brief Вставляет пару "ключ-значение" в хеш-таблицу
    //! \param key Ключ для вставки
    //! \param value Значение для вставки
    //! \return true, если вставка прошла успешно; false, если ключ уже существует
    bool Insert(const std::string& key, const std::string& value);

    //! \brief Удаляет пару "ключ-значение" по ключу из хеш-таблицы
    //! \param key Ключ, который нужно удалить
    //! \return true, если ключ был найден и удалён; false в противном случае
    bool Remove(const std::string& key);

    //! \brief Ищет значение по ключу в хеш-таблице
    //! \param key Ключ, по которому ищется значение
    //! \return Найденное значение или пустая строка если не найдено
    std::string Search(const std::string& key);

    //! \brief Выводит состояние хеш-таблицы
    void Display() const;
};

#endif