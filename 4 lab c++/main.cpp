#include <iostream>
#include "Dictionary.h"

//! \brief Выводит главное меню программы
void ShowMenu() {
    std::cout << "\n=== МЕНЮ СЛОВАРЯ ===" << std::endl;
    std::cout << "1. Добавить (key, value)" << std::endl;
    std::cout << "2. Удалить по key" << std::endl;
    std::cout << "3. Найти value по key" << std::endl;
    std::cout << "4. Показать словарь и хеш-таблицу" << std::endl;
    std::cout << "5. Сменить метод разрешения коллизий" << std::endl;
    std::cout << "0. Выход" << std::endl;
    std::cout << "Выберите действие: ";
}

//! \brief Главная функция программы
int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "СЛОВАРЬ НА ОСНОВЕ ХЕШ-ТАБЛИЦЫ" << std::endl;
    std::cout << "=============================" << std::endl;

    int collisionMethod = 1; 
    int choice;
    std::string key, value;

   
    Dictionary<ChainingHashTable>* dictChain = new Dictionary<ChainingHashTable>();
    Dictionary<OpenAddressingHashTable>* dictOpen = new Dictionary<OpenAddressingHashTable>();

    do {
        ShowMenu();
        std::cin >> choice;

        switch (choice) {
        case 1: {
            std::cout << "Введите key: ";
            std::cin >> key;
            std::cout << "Введите value: ";
            std::cin >> value;

            if (collisionMethod == 1) {
                dictChain->Add(key, value);
            }
            else {
                dictOpen->Add(key, value);
            }
            break;
        }

        case 2: {
            std::cout << "Введите key для удаления: ";
            std::cin >> key;

            if (collisionMethod == 1) {
                dictChain->Remove(key);
            }
            else {
                dictOpen->Remove(key);
            }
            break;
        }

        case 3: {
            std::cout << "Введите key для поиска: ";
            std::cin >> key;

            if (collisionMethod == 1) {
                dictChain->Find(key);
            }
            else {
                dictOpen->Find(key);
            }
            break;
        }

        case 4: {
            if (collisionMethod == 1) {
                dictChain->Display();
            }
            else {
                dictOpen->Display();
            }
            break;
        }

        case 5: {
            std::cout << "Выберите метод разрешения коллизий:" << std::endl;
            std::cout << "1. Метод цепочек" << std::endl;
            std::cout << "2. Метод открытой адресации с двойным хешированием" << std::endl;
            std::cout << "Ваш выбор: ";
            std::cin >> collisionMethod;

            if (collisionMethod == 1) {
                std::cout << ">>> Выбран метод цепочек" << std::endl;
            }
            else {
                std::cout << ">>> Выбран метод открытой адресации" << std::endl;
            }
            break;
        }

        case 0: {
            std::cout << "Выход из программы..." << std::endl;
            break;
        }

        default: {
            std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
            break;
        }
        }

    } while (choice != 0);

    delete dictChain;
    delete dictOpen;

    return 0;
}