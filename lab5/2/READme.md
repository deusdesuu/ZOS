## 2. Смоделировать механизм рандеву для решения задачи нахождения значения функции ex по ее разложению в ряд Маклорена. В качестве вызывающей задачи взять функцию нахождения суммы элементов ряда, а в качестве обслуживающих задач – функцию нахождения факториала и функцию нахождения степени аргумента.

### По задаче:
- sum - вызывающая задача
- pow_service & fac_service - обслуживающие

### Константы и глобальные переменные:

<img width="239" height="250" alt="image" src="https://github.com/user-attachments/assets/4f8cf20d-0b05-4e7d-bf4c-5891704e5985" />

### sum

<img width="423" height="374" alt="image" src="https://github.com/user-attachments/assets/904fe6f6-5704-4073-8a05-c8df011d5bd0" />

- ставит события hRequestPow & hRequestFac в состояние "событие произошло"
- ждет ответа от обслуживающих
- считает сумму

### pow_service & fac_service:

<img width="705" height="247" alt="image" src="https://github.com/user-attachments/assets/ef55820f-f270-4829-889b-286b465ba5d0" />

<img width="710" height="207" alt="image" src="https://github.com/user-attachments/assets/99ca1646-74be-49ce-9b04-f7a31db7c368" />

- пока не hEndProgram
- каждая ждет свое событие вызова
- считает свою переменную
- ставит свое событие готовности результата

### _tmain:

<img width="646" height="574" alt="image" src="https://github.com/user-attachments/assets/3a0c53a3-4014-412d-bf7a-f6359224fb36" />

### Результат работы программы:

<img width="332" height="76" alt="image" src="https://github.com/user-attachments/assets/6b37ba5f-7764-43d8-b232-ab0c8bf2c736" />

