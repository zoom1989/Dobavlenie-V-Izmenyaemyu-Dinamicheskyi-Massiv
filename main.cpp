#include <iostream>
#include <clocale>

void print_dynamic_array(int* arr, int logical_size, int actual_size) {
    for (int i = 0; i < actual_size; ++i) {
        if (i < logical_size) {
            std::cout << arr[i] << " ";
        }
        else {
            std::cout << "_ ";
        }
    }
    std::cout << std::endl;
}

int* append_to_dynamic_array(int* arr, int& logical_size, int& actual_size, int new_element) {
    if (logical_size < actual_size) {
        // Есть место в запасе
        arr[logical_size] = new_element;
        logical_size++;
    }
    else {
        // Места нет — создаём массив в 2 раза больше
        int new_actual_size = actual_size * 2;
        int* new_arr = new int[new_actual_size];

        // Копируем старые элементы
        for (int i = 0; i < logical_size; ++i) {
            new_arr[i] = arr[i];
        }

        // Добавляем новый элемент
        new_arr[logical_size] = new_element;
        logical_size++;
        actual_size = new_actual_size;

        // Удаляем старый массив
        delete[] arr;

        return new_arr;
    }

    return arr;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int actual_size, logical_size;

    std::cout << "Vvedite fakticheskyi razmer massiva: ";
    std::cin >> actual_size;

    std::cout << "Введите Logicheskyi razmer massiva: ";
    std::cin >> logical_size;

    if (logical_size > actual_size) {
        std::cout << "Oshibka! Logicheskyi razmer massiva ne mozhet prevyshat fakticheskyi!" << std::endl;
        return 1;
    }

    int* arr = new int[actual_size];

    for (int i = 0; i < logical_size; ++i) {
        std::cout << "Vvedite arr[" << i << "]: ";
        std::cin >> arr[i];
    }

    std::cout << "Dinamicheskyi massiv: ";
    print_dynamic_array(arr, logical_size, actual_size);

    int new_element;
    while (true) {
        std::cout << "Vvedite element dlya dobsvleniya: ";
        std::cin >> new_element;

        if (new_element == 0) {
            break;
        }

        arr = append_to_dynamic_array(arr, logical_size, actual_size, new_element);

        std::cout << "Dinamicheskyi massiv: ";
        print_dynamic_array(arr, logical_size, actual_size);
    }

    std::cout << "Spasibo! Vash massiv: ";
    print_dynamic_array(arr, logical_size, actual_size);

    delete[] arr;

    return 0;
}