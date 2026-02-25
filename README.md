Task 1. Efficient Sorting Algorithms
Implement a template class Sort that includes three STATIC methods: one implementing a simple sorting algorithm, and any two of the following four:

Shell sort,
Recursive merge sort,
Heap sort,
Quicksort with a SINGLE recursive call.

All sorts must be indirect (the methods must use arrays of pointers). All methods must return the number of element comparisons performed.
Additionally, the Sort class must include a static method to check indirect ordering.
Implement a class representing participants of a programming olympiad. Each participant has a unique ID (in the order of application submission). Participants' results are evaluated by 4 parameters: number of solved problems (0‑5), time spent (60‑300 min.), total score (0‑25), number of unsuccessful attempts (0‑20). When determining the rank, the parameters are considered in descending order of importance: total score, number of solved problems, time spent, number of unsuccessful attempts (less is better), and finally the application ID.
Required methods:

default constructor (random attribute values within the specified ranges),
comparison operator for objects,
overloaded stream output operator for a participant's results (in one line, to allow forming a results table),
static method to output the table header.

In the main function, demonstrate the ordering of a random array of integers.
