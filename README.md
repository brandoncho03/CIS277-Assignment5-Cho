# CIS-277 Assignment 5: Campus Graph Search

## Student

Brandon Cho

## Design

Tried to picture a graph based on what I learned from notes and past experience. More details in Design section. 

### Initial plan

- **Pair to neighbors:** for walkway (u, v), add v to row u and u to row v. Then
  sort each row and remove repeats.
- **BFS queue:** holds vertex IDs that are discovered but not yet processed.
- **Parents:** record a vertex's parent the first time it is discovered, at the
  same moment it is marked visited and queued.
- **DFS:** when a call has no unseen neighbor left, it returns to the call that
  made it, which continues with its next neighbor.

### Graph

```
Something like this:
A --- B --- D
|           |
C --------- E --- F

IDs: A=0 B=1 C=2 D=3 E=4 F=5
```

### Predictions

BFS path A to F: A, C, E, F. DFS order from A: A, B, D, E, C, F.

| After processing vs Queue (front first) vs New parents |
| A | B, C | B←A, C←A |
| B | C, D | D←B |
| C | D, E | E←C |

The first DFS call to finish is C's, because both its neighbors are already
marked. The call for E resumes and goes on to F.

## How to Compile

```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp GraphSearch.cpp -o student_tests
```

## How to Run

```
./campus_search
./student_tests
python3 validate.py
```

## Tests and Results

The predictions above matched the program's results.

| Input | Expected | Actual | Result |
| Campus adjacency lists | A:B,C B:A,D C:A,E D:B,E E:C,D,F F:E | Same | Pass |
| Original, A to F | BFS ACEF; DFS ABDECF | Same | Pass |
| C-E closed, A to F | BFS ABDEF; DFS ABDEFC | Same | Pass |
| E-F closed, A to F | BFS empty; DFS ABDEC | Same | Pass |
| Original, A to A | BFS A; DFS ABDECF | Same | Pass |
| Changed input: add walkway A-F | BFS AF; DFS ABDECF | Same | Pass |
| Repeated and reversed edges, isolated vertex | One entry each; empty row kept | Same | Pass |
| validate.py | All public checks pass | All passed | Pass |

## Analysis Questions

**1. Why does C stay ahead of D after B is processed?** C was queued while
processing A, before B added D, and the queue is FIFO. So C is processed first,
discovers E first and becomes E's parent. D sees E already marked.

**2. What does C's DFS call do when both neighbors are marked?** It makes no
further calls and returns. On the original map, E's call resumes and visits F.

**3. Bounds.** buildGraph sorts each row: O(V + E log E) time and O(V + E)
space. BFS takes O(V + E) time, with O(V) space for the visited list, parents,
queue and returned path. DFS takes O(V + E) time, with O(V) space for visited
statee, the recursion stack (up to V calls) and the returned order. The graph
itself uses O(V + E) space.

## Reused Code

No code from the in-class BFS exercise was reused.

## AI Use

I tried to use ChatGPT to assist me in coding this time and see how different models might give me different answers. I stylized my code to how I code. Used some external sources for questions to make sure I fully answer the questions. 
