#include <iostream>
#include <vector>
#include <string>
#include <cctype>


// Узел дерева, соответствующий одной паре скобок
// Мы сознательно НЕ храним здесь строки: только индексы в исходной строке и связи
struct Node {
    int l = -1;              // inclusive: первый символ внутри пары скобок  '(' [l ... r] ')'
    int r = -1;              // inclusive: последний символ внутри пары скобок
    int parent = -1;         // индекс родителя в векторе nodes
    int first_child = -1;    // индекс первого ребёнка (или -1)
    int last_child  = -1;    // индекс последнего ребёнка (или -1)
    int next_sibling = -1;   // односвязный список: следующий брат (ребёнок того же родителя)
};


// Печать подстроки s[l..r] без копий (ни substr, ни временных строк)
// Мини-трим по краям: сдвигаем индексы, не создавая новых буферов
// Важно: приводим к unsigned char при вызове isspace, чтобы избежать UB на отрицательных char
static inline void print_trimmed(const std::string& s, int l, int r) {
    while (l <= r && std::isspace(static_cast<unsigned char>(s[l]))) ++l;
    while (l <= r && std::isspace(static_cast<unsigned char>(s[r]))) --r;
    if (l <= r) {
        std::cout.write(&s[l], r - l + 1);
    }
    std::cout.put('\n');
}


// Обход PRE-ORDER: родитель -> дети (внешняя подстрока печатается раньше вложенных)
void dfs_preorder(const std::string& s, const std::vector<Node>& nodes, int v, int depth = 0) {
    if (v != 0) {  // 0 -- фиктивный корень (не печатаем его содержимое)
        print_trimmed(s, nodes[v].l, nodes[v].r);
    }
    for (int u = nodes[v].first_child; u != -1; u = nodes[u].next_sibling)
        dfs_preorder(s, nodes, u, depth + 1);
}


// Обход POST-ORDER: дети -> родитель (сначала печатаем самые внутренние)
// Это соответствует порядку, который вы бы получили, печатая при встрече каждой закрывающей скобки
void dfs_postorder(const std::string& s, const std::vector<Node>& nodes, int v, int depth = 0) {
    for (int u = nodes[v].first_child; u != -1; u = nodes[u].next_sibling)
        dfs_postorder(s, nodes, u, depth + 1);
    if (v != 0) {  // 0 -- фиктивный корень
        print_trimmed(s, nodes[v].l, nodes[v].r);
    }
}


// Построение дерева за один проход по строке
// Поддерживаем стек текущей ветки через индексы узлов
// Но чтобы избежать динамики std::stack, используем простой вектор как стек
std::vector<Node> build_tree(const std::string& s) {
    std::vector<Node> nodes;
    nodes.reserve(s.size());  // Верхняя оценка количества пар скобок — не хуже O(n)
    nodes.push_back(Node{});  // nodes[0] -- фиктивный корень для удобной связи «дети верхнего уровня»

    std::vector<int> stack;  // Стек индексов узлов (открытых пар скобок)
    stack.reserve(64);
    stack.push_back(0);  // Текущий родитель -- фиктивный корень

    for (int i = 0; i < (int)s.size(); ++i) {
        char c = s[i];

        if (c == '(') {
            // Открывается новая пара скобок -> создаём узел:
            // l = i + 1 (первый символ СОДЕРЖИМОГО внутри скобок)
            // parent = stack.back() (текущий узел на вершине стека)
            Node nd;
            nd.l = i + 1;
            nd.parent = stack.back();
            int id = (int)nodes.size();
            nodes.push_back(nd);

            // Линкуем узел как последнего ребёнка родителя.
            Node &p = nodes[nd.parent];
            if (p.first_child == -1) {
                p.first_child = p.last_child = id;
            } else {
                nodes[p.last_child].next_sibling = id;
                p.last_child = id;
            }

            // Делаем его текущим открытым (кладём на стек)
            stack.push_back(id);
        }
        else if (c == ')') {
            // Закрывается пара скобок. Должен быть соответствующий открытый узел на стеке
            if (stack.size() <= 1) {
                // Нет соответствующей открывающей — несбалансированная ')' (можно обработать иначе)
                continue;
            }
            int id = stack.back();
            stack.pop_back();

            // Последний символ содержимого i - 1 (символ перед ')')
            nodes[id].r = i - 1;
        }
        // Остальные символы нас не интересуют
    }

    // Если после прохода stack.size() > 1, значит есть незакрытые '('
    // Узлы с r == -1 помечают незавершённые пары

    return nodes;
}


int main() {
    std::string s = "( Пгор || Ппик ) && ( (Gпол < 9000 && NY) > Ny_max_9000+0.1 || ( 9000 <= Gпол || Gпол < 10000 ) && NY > Ny_max_10000+0.1 || 10000 <= Gпол && NY > Ny_max_11100+0.1)";

    // Строим дерево скобок за один проход.
    auto nodes = build_tree(s);

    // Печатаем ВСЕ подстроки между парными скобками без выделения памяти для строк

    // Порядок А: изнутри-наружу (внутренние раньше внешних (как в примере))
    // dfs_postorder(s, nodes, 0);

    // Порядок Б: снаружи-внутрь (сначала внешние, затем вложенные)
    dfs_preorder(s, nodes, 0);

    return 0;
}
