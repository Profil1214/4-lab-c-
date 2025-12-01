#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <string>
#include "HashTable.h"

//! \brief Структура данных словарь на основе хеш-таблицы
template<typename HashTableType>
class Dictionary
{
private:
    HashTableType HashTable;

public:
    //! \brief Добавляет пару "ключ-значение" в словарь
    //! \param key Ключ
    //! \param value Значение
    void Add(const std::string& key, const std::string& value);

    //! \brief Удаляет пару "ключ-значение" по ключу
    //! \param key Ключ
    void Remove(const std::string& key);

    //! \brief Ищет значение по ключу в словаре
    //! \param key Ключ
    void Find(const std::string& key);

    //! \brief Выводит состояние словаря и хеш-таблицы
    void Display() const;
};

#endif