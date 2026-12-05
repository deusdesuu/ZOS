## 2. В текстовом файле находится текст произвольной длины на английском языке. Необходимо выполнить шифрование этого текста по следующему алгоритму:
### - все буквы в тексте преобразуются в заглавные
### - каждая буква заменяется на следующую по алфавиту, т.е. А заменяется на В, В – на С, и т.д. Буква Z должна быть заменена на A
### Зашифрованный текст должен быть помещен в новый текстовый файл
### Выборку текста из файла выполняет один поток, который считывает символы последовательно в буфер, длиной m символов. Каждый новый символ записывается в первую свободную ячейку с конца буфера.
### Шифрование текста осуществляют n потоков-шифровщиков, которые модифицируют буквы в буфере по указанным правилам.
### Запись шифрованного текста выполняет третий поток, который вычитывает символы из буфера от начала к концу и освобождает ячейки для записи новых символов.

### Алгоритм решения:

- заведем 2 очереди-буфера
```
std::queue<char> qinput;
std::queue<char> qoutput;
```
- qinput будет предназначена для считывания символов из файла
- потоки шифровщики будут брать символы с вершины очереди, обрабатывать и класть во вторую очередь
- qoutput предназначена для вывода преобразованных символов в выходной файл
- по сути имеем схему Писатель -> Читатель + Писатель -> Читатель

### Константы и глобальные переменные

<img width="387" height="353" alt="image" src="https://github.com/user-attachments/assets/60e5a257-52ab-4f11-b6e4-a1845e2f4035" />

### Поток считывания из файла

<img width="496" height="508" alt="image" src="https://github.com/user-attachments/assets/01a84164-60d3-4d7f-b761-3ad7f38028ec" />

Считываем символы из файла в qinput<char>, если достигли конца файла, то кладем 0, для последующего завершения остальных процессов

### Потоки-шифровщики

<img width="509" height="784" alt="image" src="https://github.com/user-attachments/assets/7e31069e-049b-4700-b8dc-8f9cc7c8c986" />

- Берем символ с вершины qinput<char>, если достигли конца файла, то завершаем работу
- Преобразовываем символ
- Кладем в qoutput<char>

### Поток записи результата в файл

<img width="476" height="433" alt="image" src="https://github.com/user-attachments/assets/4b59697f-9426-4b6f-b10a-1a2856029e39" />

- Берем символ с вершины qoutput<char> и записываем в файл
- c = 0 для выхода кладем в очередь из _tmain, после окончания работы потоков-шифровщиков

### Инициализация и запуск потоков

<img width="704" height="798" alt="image" src="https://github.com/user-attachments/assets/a64536ac-a2e0-4123-b2cb-46847370ce23" />

- Дешифрование текста происходит аналогичным образом, единственное, нет перехода обратно к строчным буквам, т.к. невозможно наверняка определить какие из них были строчными

### Результат работы программы

Исходный:
```
When someone thinks of Australia, they tend to picture hot deserts and dangerous animals. But the country is also home to some of the cutest creatures on the planet. The koala is one of them, a tiny, fluffy bear that looks like it wouldn't hurt a fly. It feeds entirely on leaves, and even through it chooses plants with a lot of proteins, it's still not enough for an active lifestyle. This is why koalas sleep up to twenty hours a day. They just don't have the energy to do anything else!
```
Зашифрованный:
```
XIFO TPNFPOF UIJOLT PG BVTUSBMJB, UIFZ UFOE UP QJDUVSF IPU EFTFSUT BOE EBOHFSPVT BOJNBMT. CVU UIF DPVOUSZ JT BMTP IPNF UP TPNF PG UIF DVUFTU DSFBUVSFT PO UIF QMBOFU. UIF LPBMB JT POF PG UIFN, B UJOZ, GMVGGZ CFBS UIBU MPPLT MJLF JU XPVMEO'U IVSU B GMZ. JU GFFET FOUJSFMZ PO MFBWFT, BOE FWFO UISPVHI JU DIPPTFT QMBOUT XJUI B MPU PG QSPUFJOT, JU'T TUJMM OPU FOPVHI GPS BO BDUJWF MJGFTUZMF. UIJT JT XIZ LPBMBT TMFFQ VQ UP UXFOUZ IPVST B EBZ. UIFZ KVTU EPO'U IBWF UIF FOFSHZ UP EP BOZUIJOH FMTF!
```
Дешифрованный:
```
WHEN SOMEONE THINKS OF AUSTRALIA, THEY TEND TO PICTURE HOT DESERTS AND DANGEROUS ANIMALS. BUT THE COUNTRY IS ALSO HOME TO SOME OF THE CUTEST CREATURES ON THE PLANET. THE KOALA IS ONE OF THEM, A TINY, FLUFFY BEAR THAT LOOKS LIKE IT WOULDN'T HURT A FLY. IT FEEDS ENTIRELY ON LEAVES, AND EVEN THROUGH IT CHOOSES PLANTS WITH A LOT OF PROTEINS, IT'S STILL NOT ENOUGH FOR AN ACTIVE LIFESTYLE. THIS IS WHY KOALAS SLEEP UP TO TWENTY HOURS A DAY. THEY JUST DON'T HAVE THE ENERGY TO DO ANYTHING ELSE!
```

