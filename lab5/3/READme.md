### 3. Даны n файлов, содержащие упорядоченные последовательности чисел. Написать программу, выполняющую слияние этих файлов в один таким образом, чтобы выборку данных из файлов и формирование результирующего файла выполняли три разных потока. Каждый из потоков выборки данных может прочитать очередное значение из своего файла только тогда, когда поток формирования результата передал соответствующее число в файл. Поток формирования результата может выполнять обработку данных только тогда, когда все потоки выборки предоставили ему данные.

### Идея:
- 2 из 3 потоков - считывают информацию (по условию)
- пусть будет 5 файлов с данными
- в каждом файле несколько отсортированных строк с числами
- построчно перенесем эти числа в результирующий файл, сохранив упорядоченность
- (MergeSort на несколько файлов)

### FileReader для работы с данными:

<img width="249" height="187" alt="image" src="https://github.com/user-attachments/assets/17ad2e54-90c7-4f13-8fde-8066cd5d0b37" />

- stream - поток файла
- line - текущая строка
- iss - поток строки

### Константы и глобальные переменные:

<img width="806" height="104" alt="image" src="https://github.com/user-attachments/assets/66b39fe0-829a-4e67-b1cf-ee4f9a38d8b2" />
<img width="272" height="136" alt="image" src="https://github.com/user-attachments/assets/8032279d-695f-4f9c-b800-50f6c37f8552" />

- readers - потоки файлов
- values - текущее число для каждого файла, которое можно записать в итоговый файл
- file_index - индекс файла из которого взяли последнее значение, для его обновления

### Потоки считыватели:

<img width="682" height="258" alt="image" src="https://github.com/user-attachments/assets/8832d221-15e6-4f5e-84bd-a4850bc44a6c" />

- пока не произошло hEndProgram
- считываем из файла fileindex новое значение из текущей строки и кладем в values[fileindex]
- событие hReply произошло - считали новое значение в массив

### next_value(int index):

<img width="396" height="127" alt="image" src="https://github.com/user-attachments/assets/e4d46e9b-ac01-4230-b1af-9d2a75902dd2" />

- если есть что считывать из строки текущего файла (index), то обновляем значение в values[index]
- иначе -1

### Поток писатель:

<img width="556" height="586" alt="image" src="https://github.com/user-attachments/assets/842e3060-dcf4-4827-85c6-898cb1e62ba2" />

- пока все элементы в values не -1 (есть файлы из которых можно считывать данные)
- переносим все файлы на следующую строку
- обновляем values
- далее в цикле Merge для нескольких строк с обновлением значений через hRequest

<img width="474" height="147" alt="image" src="https://github.com/user-attachments/assets/cd97cec1-52f9-40ae-9b8e-c1b778478cf6" />

- перенос всех файлов на следующую строку
- обновляем потоки для строк

### Еще вспомогательные ф-ии:

<img width="531" height="287" alt="image" src="https://github.com/user-attachments/assets/17be6ffc-72f9-444d-90b8-766065358334" />

индекс минимального (!= -1) элемента в values, -1, если все элементы == -1

<img width="377" height="29" alt="image" src="https://github.com/user-attachments/assets/2c40c0e3-e991-455d-bcf8-23b7fc1bdf5f" />

индекс потока читателя по номеру файла

### _tmain:

<img width="659" height="669" alt="image" src="https://github.com/user-attachments/assets/be22364c-fa01-486c-843c-8bd5a5f73f91" />

