# Задачи върху дървета 2.

Във всички задачи с двоични дървета използваме следния възел:

```c++
template <class T>
struct Node
{
    T data;
    Node* left;
    Node* right;
    Node(const T& data, Node* left = nullptr, Node* right = nullptr)
        : data(data), left(left), right(right) {};
};
```

![Пример](media/ExampleTree.png)

```c++
Node<int>* root = new Node<int>(50);
Node<int>* n1 = new Node<int>(25);
Node<int>* n2 = new Node<int>(75);
Node<int>* n3 = new Node<int>(12);
Node<int>* n4 = new Node<int>(30);
Node<int>* n5 = new Node<int>(60);
Node<int>* n6 = new Node<int>(85);
Node<int>* n7 = new Node<int>(52);
Node<int>* n8 = new Node<int>(70);

root->left = n1;
root->right = n2;
n1->left = n3;
n1->right = n4;
n2->left = n5;
n2->right = n6;
n5->left = n7;
n5->right = n8;
```

![Пример](media/ExampleTree2.png)

```c++
Node<int>* root = new Node<int>(5);
root->children.push_back(new Node<int>(3));
root->children.push_back(new Node<int>(9));
root->children.push_back(new Node<int>(3));

root->children[0]->children.push_back(new Node<int>(4));
root->children[0]->children.push_back(new Node<int>(3));
root->children[0]->children.push_back(new Node<int>(7));

root->children[0]->children[2]->children.push_back(new Node<int>(9));

root->children[2]->children.push_back(new Node<int>(5));
root->children[2]->children.push_back(new Node<int>(4));

root->children[2]->children[0]->children.push_back(new Node<int>(2));
root->children[2]->children[1]->children.push_back(new Node<int>(9));
```

## Задача 1 (Контролно) 
Ниво L на двоично дърво съдържа всички възли на дървото, които се намират на разстояние L от корена на дървото.  
(*Заб.:* приемаме, че коренът е на ниво 0, преките му наследници - на ниво 1 и т.н.).  
Да се напише функция, която приема като параметри указатели към корените на две двоични дървета от цели числа и *проверява дали е вярно, че елементите на всяко ниво L на едното дърво съвпадат с елементите на съответното ниво L на другото дърво*.

```c++
Node<int>* root1 = new Node<int>(1);
Node<int>* n1 = new Node<int>(2);
Node<int>* n2 = new Node<int>(3);
Node<int>* n3 = new Node<int>(4);
Node<int>* n4 = new Node<int>(5);
root1->left = n1;
root1->right = n2;
n2->left = n3;
n2->right = n4;

Node<int>* root2 = new Node<int>(1);
Node<int>* n11 = new Node<int>(3);
Node<int>* n22 = new Node<int>(2);
Node<int>* n33 = new Node<int>(5);
Node<int>* n44 = new Node<int>(4);
root2->left = n11;
root2->right = n22;
n22->left = n33;
n22->right = n44;
```

## Задача 2 (Контролно) 
Създайте (чрез включване) _**двоично наредено дърво от интервали от числа ([a, b], a <= b)**_.  
Наредбата в дървото да бъде по *средната стойност на интервала*.  
Намерете *максималния интервал от дървото* (спрямо описаната наредба в него), *чието сечение с всеки един от другите интервали е непразно*, или върнете [0, 0], ако такъв няма.  
Използвайте *наредеността* на дървото, където е удачно.  

```c++
Node<Interval>* root = new  Node<Interval>({ 8,12 });
Node<Interval>* n1 = new    Node<Interval>({ 6,10 }); // Replace with {6,8} and maxInterval(root) will return {8,12}
Node<Interval>* n2 = new    Node<Interval>({ 10,20 });
Node<Interval>* n3 = new    Node<Interval>({ 7,12 });
Node<Interval>* n4 = new    Node<Interval>({ 11,18 });
Node<Interval>* n5 = new    Node<Interval>({ 10,30 });
root->left = n1;
root->right = n2;
n1->right = n3;
n2->left = n4;
n2->right = n5;
```


## Задача 3 
Да се напише функция, която приема двоично дърво от естествени числа и връща *дали в дървото има път от листо до друго листо, "минаващ" през корена, само с четни числа*.  

## Задача 4
 Да се напише функция, която приема двоично дърво T и двоично дърво R и *проверява дали R е поддърво на T*.  

## Задача 5 (Контролно) 

Дадено е двоично дърво (дърво за търсене).
Да се напише функция, която по подаден указател към корен
на дърво определя дали съществуват две нива в дървото, за които е
изпълнено, че сумата от елементите на едното ниво съвпада със сумата от
елементите на другото ниво.
Приема се, че функцията ще работи за всички типове Т, за които операцията + e
предефинирана.

## Задача 6 
При даден корен на двоично дърво, върнете дължината на диаметъра на дървото.

Диаметърът на двоично дърво е дължината на най-дългия път между два възела в дървото. Дължината на път е броят на ребрата в него. Този път може да минава през корена, но може и да не минава.

## Задача 7 (Държавен изпит)

Дърво с етикети ще наричаме кореново дърво $T = (V, E, r)$ с множество от върхове $V$, множество от ребра $E$ и корен $r$, за което са дефинирани две допълнителни функции:

$$
\text{value} : E \rightarrow \{n \in \mathbb{N} \mid 0 \leq n < 2^{32}\} \quad \text{и} \quad \text{label} : E \rightarrow \{a, b, ..., z\}.
$$

Клон в $T$ ще наричаме път $\pi = (v_0, v_1, ..., v_n)$, за който $v_n$ е листо на $T$ и $v_i$ е родител на $v_{i+1}$ за всяко $i < n$.  
За всеки клон $\pi = (v_0, v_1, ..., v_n)$ дефинираме:

$$
\text{val}(\pi) = \sum_{i=0}^{n-1} \text{value}(\langle v_i, v_{i+1} \rangle) \quad \text{и} \quad
\text{word}(\pi) = \text{label}(\langle v_0, v_1 \rangle)\text{label}(\langle v_1, v_2 \rangle)...\text{label}(\langle v_{n-1}, v_n \rangle).
$$

Тук $\langle v_i, v_{i+1} \rangle$ е реброто от $v_i$ към $v_{i+1}$. Стойностите и етикетите са върху ребрата, а не върху върховете.

---

- **А)** Да се избере, дефинира и опише подходящо представяне на дърво от описания вид.

- **Б)** За така дефинираното представяне да се реализира функцията:

  ```
  CommonBranches(<labeled tree> T, <vertex> u, <vertex> v, <integer> k),
  ```

  която по дадено дърво с етикети $T = (V, E, r)$, два негови върха $u$ и $v$ и естествено число $k$ извежда на стандартния изход всички думи $w$, за които има клони $\pi_u$ и $\pi_v$ с начало $u$ и съответно $v$, за които $\text{word}(\pi_u) = \text{word}(\pi_v) = w$ и $\text{val}(\pi_u) + \text{val}(\pi_v) = k$.

---

### Забележки:
- Отделните думи да са разделени със символа за нов ред. Една дума може да се извежда повече от веднъж.
- Функционалности на структурата дърво с етикети, които нямат отношение към задачата и не се използват във функцията `CommonBranches`, няма да бъдат оценявани.

### Представяне (част А)

Всеки връх пази списък с ребрата към децата си. Всяко ребро пази своята стойност, своя етикет и указател към детето. Листо е връх без ребра. Дървото се задава с указател към корена.  
Стойностите са по-малки от $2^{32}$, затова реброто пази `uint32_t`. Сумата по клон може да е по-голяма, затова сумите и $k$ са `uint64_t`.

```c++
struct Node;

struct Edge
{
    uint32_t value;
    char label;
    Node* child;
};

struct Node
{
    std::vector<Edge> children;
};
```

### Пример

Всяко ребро е записано като `етикет/стойност`.

```c++
/*
            r
      b/1       b/1
      x         y
   c/1  d/2     c/1
   x1   x2      y1
*/

Node r, x, y, x1, x2, y1;
r.children.push_back({ 1, 'b', &x });
r.children.push_back({ 1, 'b', &y });
x.children.push_back({ 1, 'c', &x1 });
x.children.push_back({ 2, 'd', &x2 });
y.children.push_back({ 1, 'c', &y1 });

CommonBranches(&r, &x, &y, 2); // c
CommonBranches(&r, &x, &y, 3); // нищо: за "d" няма клон от y
```
