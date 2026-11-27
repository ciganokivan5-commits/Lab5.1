#include <stdio.h>              // Підключаємо стандартну бібліотеку вводу-виводу (FILE, fopen, fscanf, fprintf, fgets, fclose, EOF)

#define ARRAY_SIZE 50           // Визначаємо константу розміру масивів (50 елементів)

int main(void) {                // Головна функція програми, з якої починається виконання
    int numbers_int_dest[ARRAY_SIZE];       // Масив цілих чисел для зчитування з файлу
    double numbers_double_dest[ARRAY_SIZE]; // Масив дійсних чисел (double) для копіювання значень
    char char_array_dest[ARRAY_SIZE];       // Масив символів для зчитування рядка з файлу
    char char_array_sourcef[ARRAY_SIZE];    // Масив символів для збереження речення, введеного користувачем

    numbers_double_dest[49] = '\0';         // Записуємо нуль-символ в останній елемент масиву double (як маркер зупинки в прикладі)
    char_array_dest[49] = '\0';             // Записуємо нуль-символ в останній елемент символьного масиву

    int i = 0;                              // Лічильник індексів для масивів

    FILE *ptr_file_source_arg;              // Вказівник на файловий потік для читання вхідних даних
    FILE *ptr_file_txt_dest;                // Вказівник на файловий потік для запису вихідних даних

    // Відкриваємо файл "source_file.txt" у режимі читання ("r") та перевіряємо, чи не повернувся NULL (у коді прикладу != 0)
    if ((ptr_file_source_arg = fopen("source_file.txt", "r")) != NULL) {
        // Зчитуємо цілі числа (%d) до кінця файлу (EOF) та контролюємо межу масиву (ARRAY_SIZE - 1), щоб не вийти за межі
        while (i < ARRAY_SIZE - 1 && fscanf(ptr_file_source_arg, "%d", &numbers_int_dest[i]) != EOF) {
            i++;                            // Збільшуємо лічильник після кожного успішно зчитаного числа
        }
        fclose(ptr_file_source_arg);        // Закриваємо потік читання після завершення роботи з файлом
    } else {
        printf("Error! File cannot be opened 1\n"); // Виводимо повідомлення про помилку, якщо файл не вдалося відкрити
        return 1;                           // Завершуємо програму з кодом помилки
    }

    numbers_int_dest[i] = '\0';             // Ставимо маркер завершення після останнього зчитаного елемента (відповідно до логіки прикладу)

    // Проходимо по масиву цілих чисел до маркера зупинки та виводимо кожне число на екран
    for (i = 0; numbers_int_dest[i] != '\0'; i++) {
        printf("%d\n", numbers_int_dest[i]); // Виводимо поточне ціле число з переходом на новий рядок
    }

    // Копіюємо значення з масиву int у масив double з неявним приведенням типів
    for (i = 0; numbers_int_dest[i] != '\0'; i++) {
        numbers_double_dest[i] = numbers_int_dest[i];
    }

    // Виводимо елементи масиву double з форматом %lf до маркера зупинки
    for (i = 0; numbers_double_dest[i] != '\0'; i++) {
        printf("%lf\n", numbers_double_dest[i]);
    }

    // Відкриваємо файл "testfile.txt" для читання ("r")
    if ((ptr_file_source_arg = fopen("testfile.txt", "r")) != NULL) {
        // Зчитуємо рядок символів до символу нового рядка '\n' (з обмеженням довжини ARRAY_SIZE - 1)
        fscanf(ptr_file_source_arg, "%49[^\n]", char_array_dest);
        fclose(ptr_file_source_arg);        // Закриваємо файл "testfile.txt"
    } else {
        printf("Error! File cannot be opened 2\n"); // Повідомлення про помилку відкриття другого файлу
        return 1;                           // Завершуємо програму з кодом помилки
    }

    // Виводимо зчитані символи по одному (%c) до завершального нуль-символа '\0'
    for (i = 0; char_array_dest[i] != '\0'; i++) {
        printf("%c\n", char_array_dest[i]);
    }

    // Відкриваємо (або створюємо) файл "dest_file.txt" у режимі запису ("w")
    if ((ptr_file_txt_dest = fopen("dest_file.txt", "w")) != NULL) {
        printf("Enter a sentence:\n");      // Просимо користувача ввести речення з клавіатури
        // Безпечно зчитуємо рядок зі стандартного вводу (stdin) розміром не більше sizeof(char_array_sourcef)
        fgets(char_array_sourcef, sizeof(char_array_sourcef), stdin);
        fprintf(ptr_file_txt_dest, "%s", char_array_sourcef); // Записуємо введений рядок у файл "dest_file.txt"
        fclose(ptr_file_txt_dest);          // Закриваємо вихідний файл
    } else {
        printf("Error! File cannot be opened 3\n"); // Повідомлення про помилку відкриття файлу на запис
        return 1;                           // Завершуємо програму з кодом помилки
    }

    return 0;                               // Успішне завершення програми
}
