#include "Dictionary.h"
#include <iostream>

//! \brief Добавляет пару "ключ-значение" в словарь
//! \param key Ключ
//! \param value Значение
template<typename HashTableType>
void Dictionary<HashTableType>::Add(const std::string& key, const std::string& value) {
    bool inserted = hashTable.Insert(key, value);
    if (inserted) {
        std::cout << ">>> ДОБАВЛЕНО: {" << key << ":" << value << "}" << std::endl;
    }
    else {
        std::cout << ">>> ОШИБКА: ключ '" << key << "' уже существует!" << std::endl;
    }
}

//! \brief Удаляет пару "ключ-значение" по ключу
//! \param key Ключ
template<typename HashTableType>
void Dictionary<HashTableType>::Remove(const std::string& key) {
    if (hashTable.Remove(key)) {
        std::cout << ">>> УДАЛЕНО: ключ '" << key << "'" << std::endl;
    }
    else {
        std::cout << ">>> НЕ НАЙДЕНО: ключ '" << key << "'" << std::endl;
    }
}

//! \brief Ищет значение по ключу в словаре
//! \param key Ключ
template<typename HashTableType>
void Dictionary<HashTableType>::Find(const std::string& key) {
    std::string value = hashTable.Search(key);
    if (!value.empty()) {
        std::cout << ">>> НАЙДЕНО: {" << key << ":" << value << "}" << std::endl;
    }
    else {
        std::cout << ">>> НЕ НАЙДЕНО: ключ '" << key << "'" << std::endl;
    }
}

//! \brief Выводит состояние словаря и хеш-таблицы
template<typename HashTableType>
void Dictionary<HashTableType>::Display() const {
    std::cout << "=== СЛОВАРЬ ===" << std::endl;
    hashTable.Display();
}


template class Dictionary<ChainingHashTable>;
template class Dictionary<OpenAddressingHashTable>;