#include "HashTable.h"

//! \brief Создает узел с ключом и значением
//! \param k Ключ
//! \param v Значение
Node::Node(const std::string& k, const std::string& v) : Key(k), Value(v), Next(nullptr) {}


//! \brief Конструктор хеш-таблицы
//! \param initialCapacity Начальная вместимость таблицы
ChainingHashTable::ChainingHashTable(int initialCapacity) : capacity(initialCapacity), size(0) {
    table.resize(capacity, nullptr);
}

//! \brief Деструктор хеш-таблицы
ChainingHashTable::~ChainingHashTable() {
    for (int i = 0; i < capacity; i++) {
        Node* current = table[i];
        while (current != nullptr) {
            Node* next = current->Next;
            delete current;
            current = next;
        }
    }
}

//! \brief Вычисляет хеш от строкового ключа методом Пирсона
//! \param key Строка-ключ, для которой вычисляется хеш
//! \return Хеш в виде int
int ChainingHashTable::PearsonHash(const std::string& key) {
    static const unsigned char permutation[256] = {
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
    unsigned char hash = 0;
    for (char c : key) {
        hash = permutation[hash ^ static_cast<unsigned char>(c)];
    }
    return hash % capacity;
}

//! \brief Разрешает коллизии методом цепочек
//! \param head Голова цепочки
//! \param key Ключ для добавления
//! \param value Значение для добавления
//! \param inserted Флаг успешности вставки
//! \return Новая голова цепочки
Node* ChainingHashTable::ResolveCollision(Node* head, const std::string& key, const std::string& value, bool& inserted) {
    Node* current = head;
    while (current != nullptr) {
        if (current->Key == key) {
            inserted = false;
            return head;
        }
        current = current->Next;
    }
    Node* newNode = new Node(key, value);
    newNode->Next = head;
    inserted = true;
    return newNode;
}

//! \brief Перехеширует таблицу при достижении коэффициента заполнения
void ChainingHashTable::Rehash() {
    int oldCapacity = capacity;
    std::vector<Node*> oldTable = table;
    capacity = capacity * grouseFactor;
    table.clear();
    table.resize(capacity, nullptr);
    size = 0;

    for (int i = 0; i < oldCapacity; i++) {
        Node* current = oldTable[i];
        while (current != nullptr) {
            Node* next = current->Next;
            int newIndex = PearsonHash(current->Key);
            current->Next = table[newIndex];
            table[newIndex] = current;
            size++;
            current = next;
        }
    }
    std::cout << ">>> ПЕРЕХЕШИРОВАНИЕ: размер таблицы увеличен до " << capacity << std::endl;
}

//! \brief Вставляет пару "ключ-значение" в хеш-таблицу
//! \param key Ключ для вставки
//! \param value Значение для вставки
//! \return true, если вставка прошла успешно; false, если ключ уже существует
bool ChainingHashTable::Insert(const std::string& key, const std::string& value) {
    if (key.empty()) return false;

    double loadFactor = static_cast<double>(size) / capacity;
    if (loadFactor > LoadFactor) {
        Rehash();
    }

    int index = PearsonHash(key);
    bool inserted = false;
    table[index] = ResolveCollision(table[index], key, value, inserted);
    if (inserted) size++;
    return inserted;
}

//! \brief Удаляет пару "ключ-значение" по ключу из хеш-таблицы
//! \param key Ключ, который нужно удалить
//! \return true, если ключ был найден и удалён; false в противном случае
bool ChainingHashTable::Remove(const std::string& key) {
    if (key.empty()) return false;

    int index = PearsonHash(key);
    Node* current = table[index];
    Node* prev = nullptr;

    while (current != nullptr) {
        if (current->Key == key) {
            if (prev == nullptr) {
                table[index] = current->Next;
            }
            else {
                prev->Next = current->Next;
            }
            delete current;
            size--;
            return true;
        }
        prev = current;
        current = current->Next;
    }
    return false;
}

//! \brief Ищет значение по ключу в хеш-таблице
//! \param key Ключ, по которому ищется значение
//! \return Найденное значение или пустая строка если не найдено
std::string ChainingHashTable::Search(const std::string& key) {
    if (key.empty()) return "";

    int index = PearsonHash(key);
    Node* current = table[index];
    while (current != nullptr) {
        if (current->Key == key) {
            return current->Value;
        }
        current = current->Next;
    }
    return "";
}

//! \brief Выводит состояние хеш-таблицы
void ChainingHashTable::Display() const {
    std::cout << "=== ХЕШ-ТАБЛИЦА (МЕТОД ЦЕПОЧЕК) ===" << std::endl;
    std::cout << "Размер: " << size << "/" << capacity << std::endl;
    std::cout << "Коэффициент заполнения: " << (static_cast<double>(size) / capacity) << std::endl;

    for (int i = 0; i < capacity; i++) {
        std::cout << "[" << i << "]: ";
        Node* current = table[i];
        if (current == nullptr) {
            std::cout << "пусто";
        }
        else {
            while (current != nullptr) {
                std::cout << "{" << current->Key << ":" << current->Value << "}";
                if (current->Next != nullptr) std::cout << " -> ";
                current = current->Next;
            }
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}


//! \brief Конструктор хеш-таблицы
//! \param initialCapacity Начальная вместимость таблицы
OpenAddressingHashTable::OpenAddressingHashTable(int initialCapacity) : capacity(initialCapacity), size(0) {
    table.resize(capacity);
}

//! \brief Вычисляет хеш от строкового ключа методом Пирсона
//! \param key Строка-ключ, для которой вычисляется хеш
//! \return Хеш в виде int
int OpenAddressingHashTable::PearsonHash(const std::string& key) {
    static const unsigned char permutation[256] = {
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
    unsigned char hash = 0;
    for (char c : key) {
        hash = permutation[hash ^ static_cast<unsigned char>(c)];
    }
    return hash % capacity;
}

//! \brief Вычисляет вторую хеш-функцию для двойного хеширования
//! \param key Строка-ключ, для которой вычисляется хеш
//! \return Вторая хеш-функция в виде int
int OpenAddressingHashTable::SecondHash(const std::string& key) {
    static const unsigned char permutation2[256] = {
        183, 86, 177, 115, 193, 135, 186, 92, 149, 93, 163, 47, 129, 161, 36, 28,
        199, 136, 95, 44, 101, 53, 200, 102, 51, 154, 191, 66, 123, 15, 176, 67,
        87, 50, 165, 179, 107, 141, 13, 138, 99, 151, 32, 114, 75, 100, 23, 64,
        10, 120, 213, 0, 125, 59, 133, 122, 89, 187, 210, 90, 196, 203, 124, 137,
        226, 17, 198, 216, 97, 140, 78, 174, 229, 214, 109, 211, 148, 168, 54, 27,
        188, 65, 113, 48, 245, 79, 119, 104, 143, 68, 30, 8, 252, 126, 225, 3,
        218, 80, 121, 212, 142, 180, 41, 185, 249, 190, 167, 40, 192, 131, 4, 112,
        182, 236, 207, 231, 84, 239, 85, 58, 1, 242, 173, 244, 105, 232, 70, 197,
        19, 55, 238, 46, 145, 24, 219, 37, 33, 69, 147, 60, 31, 206, 152, 2,
        234, 220, 5, 117, 228, 195, 132, 215, 45, 223, 73, 217, 164, 35, 21, 57,
        162, 250, 7, 20, 128, 72, 189, 110, 227, 146, 169, 201, 96, 56, 52, 139,
        155, 184, 11, 237, 88, 127, 12, 205, 248, 81, 134, 222, 175, 18, 221, 233,
        76, 98, 247, 202, 144, 83, 170, 158, 9, 16, 25, 253, 209, 82, 106, 171,
        230, 118, 74, 254, 130, 156, 26, 251, 22, 178, 240, 29, 61, 243, 111, 14,
        194, 108, 208, 103, 224, 34, 157, 43, 204, 153, 38, 150, 39, 62, 235, 49,
        94, 181, 159, 246, 116, 63, 241, 71, 160, 42, 172, 6, 255, 77, 166, 91
    };
    unsigned char hash = 0;
    for (char c : key) {
        hash = permutation2[hash ^ static_cast<unsigned char>(c)];
    }
    return (hash % (capacity - 2)) + 1;
}

//! \brief Вычисляет итоговый индекс методом двойного хеширования
//! \param key Ключ
//! \param attempt Номер попытки
//! \return Индекс в таблице
int OpenAddressingHashTable::DoubleHash(const std::string& key, int attempt) {
    int hash1 = PearsonHash(key);
    int hash2 = SecondHash(key);
    return (hash1 + attempt * hash2) % capacity;
}

//! \brief Перехеширует таблицу при достижении коэффициента заполнения
void OpenAddressingHashTable::Rehash() {
    int oldCapacity = capacity;
    std::vector<Slot> oldTable = table;
    capacity = capacity * grouseFactor;
    table.clear();
    table.resize(capacity);
    size = 0;

    for (int i = 0; i < oldCapacity; i++) {
        if (oldTable[i].occupied && !oldTable[i].deleted) {
            Insert(oldTable[i].key, oldTable[i].value);
        }
    }
    std::cout << ">>> ПЕРЕХЕШИРОВАНИЕ: размер таблицы увеличен до " << capacity << std::endl;
}

//! \brief Вставляет пару "ключ-значение" в хеш-таблицу
//! \param key Ключ для вставки
//! \param value Значение для вставки
//! \return true, если вставка прошла успешно; false, если ключ уже существует
bool OpenAddressingHashTable::Insert(const std::string& key, const std::string& value) {
    if (key.empty()) return false;

    double loadFactor = static_cast<double>(size) / capacity;
    if (loadFactor > LoadFactor) {
        Rehash();
    }

    for (int attempt = 0; attempt < capacity; attempt++) {
        int index = DoubleHash(key, attempt);

        if (!table[index].occupied || table[index].deleted) {
            table[index].key = key;
            table[index].value = value;
            table[index].occupied = true;
            table[index].deleted = false;
            size++;
            return true;
        }

        if (table[index].key == key) {
            return false;
        }
    }
    return false;
}

//! \brief Удаляет пару "ключ-значение" по ключу из хеш-таблицы
//! \param key Ключ, который нужно удалить
//! \return true, если ключ был найден и удалён; false в противном случае
bool OpenAddressingHashTable::Remove(const std::string& key) {
    if (key.empty()) return false;

    for (int attempt = 0; attempt < capacity; attempt++) {
        int index = DoubleHash(key, attempt);

        if (!table[index].occupied && !table[index].deleted) {
            return false;
        }

        if (table[index].occupied && !table[index].deleted && table[index].key == key) {
            table[index].deleted = true;
            table[index].occupied = false;
            size--;
            return true;
        }
    }
    return false;
}

//! \brief Ищет значение по ключу в хеш-таблице
//! \param key Ключ, по которому ищется значение
//! \return Найденное значение или пустая строка если не найдено
std::string OpenAddressingHashTable::Search(const std::string& key) {
    if (key.empty()) return "";

    for (int attempt = 0; attempt < capacity; attempt++) {
        int index = DoubleHash(key, attempt);

        if (!table[index].occupied && !table[index].deleted) {
            return "";
        }

        if (table[index].occupied && !table[index].deleted && table[index].key == key) {
            return table[index].value;
        }
    }
    return "";
}

//! \brief Выводит состояние хеш-таблицы
void OpenAddressingHashTable::Display() const {
    std::cout << "=== ХЕШ-ТАБЛИЦА (ОТКРЫТАЯ АДРЕСАЦИЯ) ===" << std::endl;
    std::cout << "Размер: " << size << "/" << capacity << std::endl;
    std::cout << "Коэффициент заполнения: " << (static_cast<double>(size) / capacity) << std::endl;

    for (int i = 0; i < capacity; i++) {
        std::cout << "[" << i << "]: ";
        if (!table[i].occupied) {
            std::cout << "пусто";
        }
        else if (table[i].deleted) {
            std::cout << "удалено";
        }
        else {
            std::cout << "{" << table[i].key << ":" << table[i].value << "}";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}