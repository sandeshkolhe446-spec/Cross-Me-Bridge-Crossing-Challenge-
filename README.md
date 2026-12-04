# Game 5: Cross Me (Bridge Crossing Challenge)

A menu-driven C console application implementing **Game 5: Cross Me (Bridge Crossing Challenge)** from the DSA Game Challenges, built with custom **Queue (FIFO)** and **Stack (LIFO)** data structures plus full **CRUD** operations.

## Data Structures Implemented
- **Circular Array Queue (`ArrayQueue`)**: Stores people waiting on the left bank (FIFO: `enqueue`, `dequeue`, `peek`, `isEmpty`, `isFull`, plus CRUD helpers `findById`, `updateById`, `removeById`).
- **Singly Linked List Stack (`LinkedStack`)**: Temporary storage for holding a heavy person off the bridge (LIFO: `push`, `pop`, `peek`, `isEmpty`).
- **Array (`crossedPeople[]`)**: Records people who have safely reached the right bank.

## Game Rules
- Bridge starts at **100% health**.
- **Normal person**: reduces bridge health by **5%**.
- **Heavy person**: reduces bridge health by **50%**.
- To handle a heavy person efficiently: `DEQUEUE` them from the front of the queue and `PUSH` them onto the temporary stack, let the normal people cross, then `POP` them from the stack and `ENQUEUE` them at the rear of the queue to cross last for bonus points.
- If bridge health drops to **0%**, the bridge collapses (**Game Over**).

## Menu & CRUD Operations
1. **Cross Bridge** (`DEQUEUE` front person -> cross bridge)
2. **Push to Stack** (`DEQUEUE` front person -> `PUSH` onto temporary stack)
3. **Pop from Stack** (`POP` top person -> `ENQUEUE` at rear of queue)
4. **Move Front to Rear** (`DEQUEUE` front -> `ENQUEUE` at rear)
5. **Create Person** (Add a new person with ID, name, and weight to the queue)
6. **Read / Find Person** (Inspect a person by ID across queue, stack, and right bank)
7. **Update Person** (Edit a waiting person's name or weight by ID)
8. **Delete Person** (Remove a waiting person from the queue by ID)
9. **Auto-Demo Optimal Solution** (Step-by-step demonstration of the Queue + Stack strategy)
10. **Reset Game** (Restore default 7 people)

## Build & Run (Windows / gcc)

```powershell
mkdir build -Force
gcc -std=c11 -Wall -Wextra -O2 -static src/main.c src/CrossMeGame.c src/ArrayQueue.c src/LinkedStack.c -o build/cross_me.exe
.\build\cross_me.exe
```

## Run Automated Tests

```powershell
gcc -std=c11 -Wall -Wextra -O2 -static tests/test_runner.c src/CrossMeGame.c src/ArrayQueue.c src/LinkedStack.c -o build/test_runner.exe
.\build\test_runner.exe
```
