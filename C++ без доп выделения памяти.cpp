#include <iostream>
#include <stack>
#include <string>
#include <cctype>


int main() {
    // Пример строки с вложенными скобками
    std::string s = "( Пгор || Ппик ) && ( (Gпол < 9000 && NY) > Ny_max_9000+0.1 || ( 9000 <= Gпол || Gпол < 10000 ) && NY > Ny_max_10000+0.1 || 10000 <= Gпол && NY > Ny_max_11100+0.1)";

    std::stack<int> st;  // Стек для хранения индексов открывающих скобок

    // Проходим строку один раз
    for (int i = 0; i < (int)s.size(); ++i) {
        char c = s[i];
        if (c == '(') {
            // Если нашли открывающую скобку, кладём её индекс в стек
            st.push(i);
        } else if (c == ')') {
            // Если нашли закрывающую скобку
            if (st.empty()) continue;

            // Берём индекс последней открывающей скобки
            int open = st.top();
            st.pop();

            // Диапазон между скобками [open+1, i-1]
            int L = open + 1, R = i - 1;

            // trim без выделений (ASCII-пробелы)
            while (L <= R && std::isspace(static_cast<unsigned char>(s[L]))) ++L;
            while (L <= R && std::isspace(static_cast<unsigned char>(s[R]))) --R;

            if (L <= R) {
                // Вывод подстрок
                std::cout.write(&s[L], R - L + 1);
                std::cout.put('\n');
            } else {
                // Пустая пара скобок "()"
                std::cout << '\n';
            }
        }
    }
    return 0;
}
