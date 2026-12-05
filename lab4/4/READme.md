### 4. Напишите программу управления пулом печати. В системе, имеется пул печати объемом n байт, поток управления пулом и m потоков, осуществляющих печать.
### Поток, получивший доступ к пулу может записать в него либо весь текст, предназначенный для печати, либо часть текста, если места в пуле недостаточно. Если места в пуле недостаточно, то поток должен быть приостановлен до тех пор, пока поток управления пулом не освободит место в пуле. Поток, начавший вывод информации в пул не может быть прерван другими потоками вывода текста до тех пор, пока не осуществит вывод всего текста. Запись текста всегда осуществляется в конец пула.
### Поток управления пулом может получить доступ к пулу только тогда, когда в пуле имеются заполненные ячейки. Чтение из пула осуществляется из начала. При этом остальное содержимое пула сдвигается к началу – выведенный на печать текст удаляется.
### Для имитации работы пула используйте потоки, читающие текстовые файлы, и поток управления, выполняющий запись текста в файл.

### Алгоритм решения:

- m потоков, каждый со своим файлов, считывают данные в пул печати
- Поток управления пулом выводит в результирующий файл

### Константы и глобальные переменные:

<img width="355" height="275" alt="image" src="https://github.com/user-attachments/assets/19ddc078-0f50-4d95-8ed6-14da88ee614c" />

### Потоки печати:

<img width="674" height="518" alt="image" src="https://github.com/user-attachments/assets/ce95d6af-73e2-4d98-b9b3-a1fd900afaa5" />

- на входе в цикл печати берем мьютекс, чтобы в каждый момент времени только один файл печатался в буфер
- по окончанию вывода файла в буфер закидываем туда 0, чтобы сигнализировать контроллеру о завершении вывода одного из файлов

### Контроллер печати:

<img width="494" height="509" alt="image" src="https://github.com/user-attachments/assets/58d2d15d-93f6-4b30-879d-80edfc9e5dcf" />

- выводим символы из буфера в результирующий файл
- разделяем файлы через \n

### Инициализация и запуск потоков:

<img width="803" height="691" alt="image" src="https://github.com/user-attachments/assets/c3567e60-dbc0-4009-bc94-00c9c1505f09" />

### Результат работы программы:

data1:
```
When someone thinks of Australia, they tend to picture hot deserts and dangerous animals. But the country is also home to some of the cutest creatures on the planet. The koala is one of them, a tiny, fluffy bear that looks like it wouldn't hurt a fly. It feeds entirely on leaves, and even through it chooses plants with a lot of proteins, it's still not enough for an active lifestyle. This is why koalas sleep up to twenty hours a day. They just don't have the energy to do anything else!
```
data2:
```
It's impossible to think of flamingos without picturing a bright splash of pink. But where do they get their signature color? The answer lies in their diet. The flamingo feeds mainly on shrimps and insects, scraping them from the mud with its hook-shaped beak. These can contain a pigment that gives its feathers that particular shade of pink. Their shade changes depending on what they feed on, with the American flamingo being one of the brightest and flashiest.
```
output:
```
It's impossible to think of flamingos without picturing a bright splash of pink. But where do they get their signature color? The answer lies in their diet. The flamingo feeds mainly on shrimps and insects, scraping them from the mud with its hook-shaped beak. These can contain a pigment that gives its feathers that particular shade of pink. Their shade changes depending on what they feed on, with the American flamingo being one of the brightest and flashiest.
When someone thinks of Australia, they tend to picture hot deserts and dangerous animals. But the country is also home to some of the cutest creatures on the planet. The koala is one of them, a tiny, fluffy bear that looks like it wouldn't hurt a fly. It feeds entirely on leaves, and even through it chooses plants with a lot of proteins, it's still not enough for an active lifestyle. This is why koalas sleep up to twenty hours a day. They just don't have the energy to do anything else!

```
