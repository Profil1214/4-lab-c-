#include "IODictionary.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <vector>
#include <algorithm>

/// <summary>
/// Конструктор по умолчанию
/// </summary>
IODictionary::IODictionary()
{
    _dictionary = new Dictionary();
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

/// <summary>
/// Деструктор
/// </summary>
IODictionary::~IODictionary()
{
    delete _dictionary;
}

/// <summary>
/// Отобразить состояние хеш-таблицы
/// </summary>
void IODictionary::DisplayHashTableState() const
{
    const HashTable* hashTable = _dictionary->GetHashTable();

    std::cout << "\n=== Состояние хеш-таблицы ===" << std::endl;
    std::cout << "Вместимость: " << hashTable->GetCapacity() << std::endl;
    std::cout << "Размер: " << hashTable->GetSize() << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Коэффициент заполнения: " << hashTable->GetLoadFactor() << std::endl;

    std::cout << "Пары ключ-значение:" << std::endl;
    for (int i = 0; i < hashTable->GetCapacity(); i++)
    {
        std::string bucketContent;
        hashTable->GetBucketState(i, bucketContent);
        std::cout << "[" << std::setw(3) << i << "]: " << bucketContent << std::endl;
    }
}

/// <summary>
/// Показать главное меню
/// </summary>
void IODictionary::ShowMenu() const
{
    std::cout << "\n=== Главное меню словаря ===" << std::endl;
    std::cout << "1. Добавить пару ключ-значение" << std::endl;
    std::cout << "2. Удалить по ключу" << std::endl;
    std::cout << "3. Найти значение по ключу" << std::endl;
    std::cout << "4. Показать текущее состояние" << std::endl;
    std::cout << "5. Очистить словарь" << std::endl;
    std::cout << "6. Выход" << std::endl;
    std::cout << "Выбор: ";
}

/// <summary>
/// Добавить пару "ключ-значение"
/// </summary>
void IODictionary::AddKeyValue()
{
    std::string key, value;
    std::cout << "Введите ключ: ";
    std::cin.ignore();
    std::getline(std::cin, key);
    std::cout << "Введите значение: ";
    std::getline(std::cin, value);

    if (_dictionary->SetValue(key, value))
    {
        std::cout << "Пара успешно добавлена!" << std::endl;
    }
    else
    {
        std::cout << "ОШИБКА: Ключ '" << key << "' уже существует!" << std::endl;
    }
}

/// <summary>
/// Удалить пару по ключу
/// </summary>
void IODictionary::RemoveByKey()
{
    std::string key;
    std::cout << "Введите ключ для удаления: ";
    std::cin.ignore();
    std::getline(std::cin, key);

    if (_dictionary->RemoveKeyValue(key))
    {
        std::cout << "Ключ успешно удален!" << std::endl;
    }
    else
    {
        std::cout << "Ключ не найден!" << std::endl;
    }
}

/// <summary>
/// Найти значение по ключу
/// </summary>
void IODictionary::FindValueByKey()
{
    std::string key, value;
    std::cout << "Введите ключ для поиска: ";
    std::cin.ignore();
    std::getline(std::cin, key);

    if (_dictionary->GetValue(key, value))
    {
        std::cout << "Значение для ключа '" << key << "': " << value << std::endl;
    }
    else
    {
        std::cout << "Ключ не найден!" << std::endl;
    }
}

/// <summary>
/// Отобразить текущее состояние
/// </summary>
void IODictionary::DisplayCurrentState() const
{
    std::cout << "\n=== Состояние словаря ===" << std::endl;
    std::cout << "Всего записей: " << _dictionary->GetSize() << std::endl;

    // Получаем все пары из словаря
    std::vector<std::pair<std::string, std::string>> pairs;
    _dictionary->GetAllPairs(pairs);

    // Сортируем по ключу для удобного отображения (как в примере)
    std::sort(pairs.begin(), pairs.end(),
        [](const std::pair<std::string, std::string>& a,
            const std::pair<std::string, std::string>& b) {
                return a.first < b.first;
        });

    // Выводим все пары
    for (const auto& pair : pairs)
    {
        std::cout << "[" << pair.first << "]: " << pair.second << std::endl;
    }

    DisplayHashTableState();
}

/// <summary>
/// Очистить словарь
/// </summary>
void IODictionary::ClearDictionary()
{
    _dictionary->Clear();
    std::cout << "Словарь очищен!" << std::endl;
}

/// <summary>
/// Запустить главный цикл программы
/// </summary>
void IODictionary::Run()
{
    int choice;

    do
    {
        ShowMenu();
        std::cin >> choice;

        switch (choice)
        {
        case 1:
        {
            AddKeyValue();
            break;
        }
        case 2:
        {
            RemoveByKey();
            break;
        }
        case 3:
        {
            FindValueByKey();
            break;
        }
        case 4:
        {
            DisplayCurrentState();
            break;
        }
        case 5:
        {
            ClearDictionary();
            break;
        }
        case 6:
        {
            std::cout << "Выход из программы..." << std::endl;
            break;
        }
        default:
        {
            std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
        }
        }
    } while (choice != 6);
}