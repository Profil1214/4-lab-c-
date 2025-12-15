/// <summary>
/// Главный файл программы
/// </summary>

#include "IODictionary.h"
#include <locale.h>
#include <iostream>

/// <summary>
/// Главная функция программы
/// </summary>
/// <returns>Код завершения программы</returns>
int main()
{
    
    setlocale(LC_ALL, "Russian");

    try
    {
        IODictionary ioDictionary;
        ioDictionary.Run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Критическая ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}