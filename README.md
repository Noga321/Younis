# HomeTaste Egypt – CS211 / SCS213 Term Project (Version 4)

Homemade food delivery system in C++ (raw dynamic arrays, no `std::vector`).

## Layout

| Path | What it is |
|------|------------|
| `HomeTasteEgypt/` | Submission sources: `Enums.h`, the 8 classes (`.h` + `.cpp`), `main.cpp`, and `UML_ClassDiagram.pdf` |
| `ID1_ID2_ID3_ID4_ID5.zip` | Ready-to-submit zip of the folder above. Rename it with your team's IDs. |
| `tools/` | Not for submission: UML generator, container unit tests, scripted sample session |

## Build and run

```bash
cd HomeTasteEgypt
g++ -std=c++11 -Wall -Wextra -o hometaste *.cpp
./hometaste
```

Memory check (scripted run that covers every menu option and rule):

```bash
valgrind --leak-check=full ./hometaste < ../tools/sample_session.txt
```

## Before submitting

1. Replace the placeholders in the header comment of every file:
   ```bash
   cd HomeTasteEgypt
   sed -i 's/<Student Full Name 1> - <ID1>/Ahmed Ali - 20240001/' *.h *.cpp   # repeat for 2..5
   ```
   Delete any unused member lines (teams can have up to 5 members).
2. Put your names in `tools/make_uml.py` (the `Team:` line) and regenerate the diagram:
   `python3 tools/make_uml.py HomeTasteEgypt/UML_ClassDiagram.pdf`
3. Re-zip the files flat, named with all team IDs, for example `20240001_20240002.zip`.

## Design map (requirement → where)

| Requirement | Implementation |
|-------------|----------------|
| Abstract base, 3-level chain | `User` → `Customer` → `VipCustomer` |
| 2 pure virtuals, virtual dtor, protected data | `User::displayInfo`, `User::getRole`, `virtual ~User()` |
| Override a function that Mid already implements, with a rule that depends on it | `VipCustomer::calculatePoints` / `recordOrder` (R8: double points and 2% cashback, no type checks) |
| Converting constructor | `VipCustomer(const Customer&, double initialCashbackEGP = 0)`, used when a VIP registers |
| Composition | `Order` holds `DeliveryDetails details` by value |
| Aggregation | `Order` → `Customer*`, `Chef*`, `Campaign*`; `Chef` → `Order**` book |
| Dynamic container | `Chef::orderBook`: capacity 2, doubles when full; copy ctor, `operator=` (self-check), dtor `delete[]` only |
| 7 operators | `DeliveryDetails ==`, `Order ==`, `Order >`, `Order <<`, `Chef +=`, `Chef -=`, `Chef <<` |
| 2 static members | `User::totalUsers`, `Order::totalOrders` |
| Polymorphic loop | `HomeTasteSystem::displayAllCustomers()` → `printUser(const User*)` |
