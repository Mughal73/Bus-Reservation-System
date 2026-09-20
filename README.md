# Bus Reservation System (C++ / DSA)

A lightweight, terminal-based Bus Reservation System built in C++ utilizing foundational Data Structures and Algorithms (DSA) concepts. The system handles real-time seat allocations, passenger tracking, dynamic cancellations, and automated waiting-list processing.

---

## 👥 Project Team Members

* **Ali Yasir**
* **Rehan Bhatti**

---

## 📌 Project Overview

This system automates terminal reservation workflows by maintaining a strict balance between allocated seats and overflow requests. When the bus reaches maximum seating capacity, new reservation requests automatically cascade into a waiting queue. Upon cancellation, released seats are recycled dynamically and assigned to the next passenger in line.

### Key Capabilities
- **Automated Seat Recycling:** Uses a circular queue mechanism to reclaim and reassign seat numbers ($1$ to $N$) upon cancellation.
- **Dynamic Waiting List:** Queues overflow passengers sequentially using a custom singly linked list FIFO queue.
- **Sorted Manifest Display:** Sorts active passenger records by seat number prior to displaying using in-place linked-list node swaps.
- **Seat Lookup:** Performs direct linear searches across passenger records to retrieve booking details by seat number.

---

## 🛠️ Data Structures & Algorithms Used

| Concept / Data Structure | Structural Implementation | Functional Role in System |
| :--- | :--- | :--- |
| **Singly Linked List** | `Passenger` Node (`id`, `name`, `seatNo`, `next`) | Dynamically stores active bookings without needing fixed array allocations. |
| **FIFO Queue** | `QueueNode` (`id`, `name`, `next`) | Manages waiting list passengers sequentially when seating reaches full capacity. |
| **Circular Queue** | Fixed-size Array with `front`/`rear` pointers | Tracks available seat IDs and manages $O(1)$ seat allocation and recycling. |
| **Bubble Sort** | In-place traversal on linked list | Rearranges nodes by ascending seat number prior to manifest rendering. |
| **Linear Search** | $O(N)$ linked list traversal | Scans passenger records to match and print details for a given seat number. |

---

## ⚙️ Architectural & Workflow Overlay


                         +-------------------+
                         |  Booking Request  |
                         +---------+---------+
                                   |
                           Is Seat Available?
                           /               \
                        (Yes)              (No)
                         /                   \
           +------------v------------+   +----v--------------------+
           | Pop Seat from           |   | Push to Waiting List    |
           | Circular Seat Queue     |   | FIFO Queue              |
           +------------+------------+   +-------------------------+
                        |
           +------------v------------+
           | Append to Booked        |
           | Passenger Linked List   |
           +-------------------------+

### Operational Workflows

1. **Seat Reservation Process**
   * The system queries the **Circular Seat Queue** for an available seat index.
   * If available ($count > 0$), a new `Passenger` node is created with the retrieved seat number and appended to the active passenger linked list.
   * If full ($count = 0$), a `QueueNode` is created and pushed to the rear of the **Waiting List Queue**.

2. **Cancellation & Promotion Process**
   * Traverses the `Passenger` linked list to locate and un-link the node matching the provided ID.
   * Returns the released seat number back into the **Circular Seat Queue** via `freeSeat()`.
   * Checks the **Waiting List Queue**: if a passenger is waiting, pops the front node, allocates the newly freed seat, and inserts them into the active passenger linked list.

3. **Manifest Sorting & Lookup**
   * **Display:** Executes an in-place pointer-driven **Bubble Sort** on the passenger linked list using `seatNo` as the key before printing.
   * **Search:** Performs a **Linear Search** from `head` to match the queried seat number and outputs passenger data.

---

## 🚀 Getting Started

### Prerequisites
- GCC/G++ Compiler (or any standard C++11 compliant compiler)
- Terminal / Command Line Interface

### Compilation & Execution

```bash
# Clone the repository
git clone [https://github.com/your-username/bus-reservation-system.git](https://github.com/your-username/bus-reservation-system.git)

# Navigate to project directory
cd bus-reservation-system

# Compile source files
g++ -std=c++11 main.cpp -o BusReservationSystem

# Run executable
./BusReservationSystem

```

```

```           
