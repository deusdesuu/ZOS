### 4. Написать 2 программы. Первая программа - меню с вариантами действий второй программы (без вывода результата). Вторая программа содержит в себе действия:
### 1 - перемножить 2 больших числа (числа спросить у пользователя)
### 2 - удалить из массива вещественных чисел дубликаты (массив дан в файле), сохранить в другой файл
### 3 - вывести самое часто встречающееся слово в тексте (файл дан) и количество вхождений
### 4 - вывести минимальный элемент среди элементов, расположенных ниже главной диагонали, и максимальный элемент, среди элементов расположенных выше побочной диагонали квадратной матрицы размером nxn (размер вводится пользователем, значения генерируются автоматически)
### 5 - вывести все простые числа от 0 до n (вводится пользователем), используя алгоритм «Решето Эратосфена»
### Примечание: обе программы должны обрабатывать случаи закрытия любой из них.


## main.cpp

- главная управляющая программа
- работает, как меню для выбора подпрограмм
- запускает подпрограммы

- инициализируем JobObject, чтобы все далее запущенные подпрограммы были привязаны к главной
- таким образом с завершением главной программы, все подпрограммы тоже будут завершать свою работу

- Инициализация JobObject'a:

<img width="789" height="216" alt="image" src="https://github.com/user-attachments/assets/b908b4da-d5d3-454e-8b42-2b4f3306c314" />

- Добавление подпрограмм:

<img width="656" height="70" alt="image" src="https://github.com/user-attachments/assets/bf51389c-56a5-4bea-9c31-d050f324c1c8" />

- принудительное завершение подпрограмм в конце работы _tmain:

```
CloseHandle(hJob);
```

- меню выбора (в цикле)

<img width="395" height="388" alt="image" src="https://github.com/user-attachments/assets/d53f7de7-49d9-44bc-93fc-2187894e3af6" />

- запуск app.exe с передачей параметра choice на вход (выбор, какую из 5 задач решать)

<img width="769" height="644" alt="image" src="https://github.com/user-attachments/assets/47726817-2bc7-497a-be88-90aaea6f80b0" />

## app.cpp

- на вход _tmain поступает параметр choice (в argv)
- подпрограмма выбирается через switch-case

<img width="527" height="446" alt="image" src="https://github.com/user-attachments/assets/97274350-5a00-448f-a670-8e063b870236" />

## Задание 1

- Для этой задачи был реализован класс BigNum, для работы с большими числами (очень большими)

<img width="787" height="524" alt="image" src="https://github.com/user-attachments/assets/bda1624c-3cb7-4083-abc3-a0dd3e6157e2" />

- объект BigNum состоит из логической переменной sign - отвечающей за знак и вектора цифр digits
- увеличение разрядов в digits слева-направо 10^0, 10^1, 10^2.........

- также для класса были реализованы логические операторы

<img width="599" height="344" alt="image" src="https://github.com/user-attachments/assets/14dfee71-0dc3-491d-99f6-6d43501c2871" />

- и простые арифметические операторы (+, -, *)

<img width="502" height="474" alt="image" src="https://github.com/user-attachments/assets/d5b6936a-1649-477d-a8db-4b7d32221c71" />

.

<img width="481" height="147" alt="image" src="https://github.com/user-attachments/assets/982fbea2-7aff-41d5-a534-47e49c936e0d" />

- умножение больших чисел было реализовано при помощи алгоритма Кароцубы (специально для этого предназначенного)
- но только для чисел, в которых 17 и более значащих цифр

<img width="723" height="840" alt="image" src="https://github.com/user-attachments/assets/604e09c6-f463-4424-82a0-4f3be9cba83d" />

### Ввод и вывод

<img width="545" height="656" alt="image" src="https://github.com/user-attachments/assets/d8eb9f83-4abd-4fdc-af90-470304666e20" />

### Пример работы

<img width="677" height="275" alt="image" src="https://github.com/user-attachments/assets/36b5439f-2807-4415-ba75-b3242157202e" />

## Задание 2

- открываем файл с числами
- считываем все в упорядоченное множество уникальных элементов (с сохранением порядка следования элементов)
- выводим элементы в результирующий файл

<img width="692" height="660" alt="image" src="https://github.com/user-attachments/assets/9cf3d7a3-5131-4931-9df1-b2c58456e56a" />

### Пример работы

<img width="729" height="288" alt="image" src="https://github.com/user-attachments/assets/5ba40ed4-befd-47f3-b9bc-1a142d7cdecb" />

floats.txt:
```
 1.5
-2.25
 3.75
 1.5
 0.5
-2.25
 10.125
 3.75
-0.75
 2.5
 1.5
 7.0
 0.5
-10.5
 4.25
 2.5
-0.75
 0.125
 7.0
-2.25
```
output.txt:
```
1.5
-2.25
3.75
0.5
10.125
-0.75
2.5
7
-10.5
4.25
0.125
```

## Задание 3:

- считываем слова из файла (посимвольно)
- не учитываем знаки по бокам (the. и the)
- не учитываем регистр (The и the)
- слова кладем в std::map
- после прохода по всему файлу выводим слово из std::map с максимальным кол-вом вхождений

<img width="606" height="836" alt="image" src="https://github.com/user-attachments/assets/7d70fca5-983d-4ade-96f5-4780936017b4" />

### Пример работы:

<img width="976" height="326" alt="image" src="https://github.com/user-attachments/assets/53a4f321-9609-45bf-a205-e088b82f2282" />

## Задание 4:

- заполняем матрицу случайными значениями
- находим минимум и максимум
- выводим результат

<img width="725" height="779" alt="image" src="https://github.com/user-attachments/assets/dfe83a2e-20f0-4672-b04c-4ed5537f224a" />

<img width="453" height="453" alt="image" src="https://github.com/user-attachments/assets/360f234c-efaa-4fd0-98aa-c11ab12741d6" />

### Пример работы:

<img width="862" height="332" alt="image" src="https://github.com/user-attachments/assets/07bbfb4f-e509-429f-8d8a-7187ba42782e" />

## Задание 5:

- заводим вектор из n + 1 логического элемента
- проходим по всем элементам
- если элемент - true, то число простое
- все элементы, кратные ему, вычеркиваем из вектора (делаем false)
- выводим результат

<img width="760" height="840" alt="image" src="https://github.com/user-attachments/assets/439428a3-2bfd-499f-9f73-afa03f6d7e0e" />

### Пример работы:

<img width="816" height="212" alt="image" src="https://github.com/user-attachments/assets/98ec4025-f49c-4037-be3e-0992e0945649" />

## Дополнение:

- Программа устроена так, что несколько подпрограмм могут работать одновременно, каждая в своем окне
- При этом при закрытии (или завершении) главной программы, все подпрограммы закрываются сами (JobObject)

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/1e59ff06-712f-4345-b643-bb7d7383d35f" />

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/f034f315-c863-41f2-8148-b099730d5137" />

