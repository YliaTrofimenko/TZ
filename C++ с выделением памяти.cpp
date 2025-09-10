#include <iostream>
#include <stack>
#include <string>
#include <cctype>


// Отбрасывание пробелов в начале и в конце строки
std::string trim(const std::string &s) {
    int start = 0, end = (int)s.size() - 1;

    // Сдвигаем индекс start пока встречаются пробелы
    while (start <= end && std::isspace((unsigned char)s[start])) start++;

    // Сдвигаем индекс end назад пока встречаются пробелы
    while (end >= start && std::isspace((unsigned char)s[end])) end--;

    // Берём подстроку без лишних пробелов
    return s.substr(start, end - start + 1);
}

int main() {
    // Пример строки с вложенными скобками
    std::string s = "( Пгор || Ппик ) && ( (Gпол < 9000 && NY) > Ny_max_9000+0.1 || ( 9000 <= Gпол || Gпол < 10000 ) && NY > Ny_max_10000+0.1 || 10000 <= Gпол && NY > Ny_max_11100+0.1)";

    std::stack<int> st; // Стек для хранения индексов открывающих скобок

    // Проходим строку один раз
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') {
            // Если нашли открывающую скобку, кладём её индекс в стек
            st.push(i);
        } else if (s[i] == ')') {
            // Если нашли закрывающую скобку
            if (!st.empty()) {
                // Берём индекс последней открывающей скобки
                int start = st.top();
                st.pop();

                // Извлекаем подстроку между скобками
                std::string sub = s.substr(start + 1, i - start - 1);

                // Убираем пробелы и печатаем результат (можно без трима, тогда будут лишние пробелы)
                std::cout << trim(sub) << "\n";
            }
        }
    }

    return 0;
}
