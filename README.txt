## Задание / Assignment

### На русском:
1. Реализовать систему управления тарифами и продажей билетов для аэропорта.  
2. Спроектировать структуру классов для предметной области (включая перечисление классов обслуживания).  
3. Обеспечить ввод/вывод через текстовое меню и валидацию вводимых данных.  
4. Организовать централизованное хранилище состояния через паттерн Singleton.  
5. Предусмотреть расчёт сумм по пассажиру и общую выручку, а также хранение истории проданных билетов.

**Реализовано:** текстовое меню для управления тарифами и регистрации продаж; добавление/удаление тарифов; регистрация пассажиров с проверкой паспортных данных (серия — 4 цифры, номер — 6 цифр); валидация ФИО и направлений (допускается дефис); цена билета в диапазоне от 1 до 2 000 000; подсчёт стоимости купленных билетов по пассажиру и общей выручки; форматированный вывод цен. Хранилище состояния организовано через Singleton (TicketOffice).

---

### In English:
1. Implement a system for managing tariffs and ticket sales for an airport.  
2. Design a class structure for the domain (including an enum for flight class).  
3. Provide input/output via a text menu and validate user input.  
4. Organize centralized state storage using the Singleton pattern.  
5. Provide calculation of totals per passenger and overall revenue, and store sold tickets history.

**Implemented:** a text menu for tariff management and ticket registration; adding/removing tariffs; passenger registration with passport validation (series — 4 digits, number — 6 digits); validation of full name and destinations (hyphen allowed); ticket price range from 1 to 2,000,000; calculation of purchased tickets cost per passenger and total revenue; formatted price output. State storage is implemented via Singleton (`TicketOffice`).