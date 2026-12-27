# Astro-Tree

A satellite network modelled with trees, written in C and built around **data structures and algorithms**: a Huffman tree, a min-heap (priority queue) and multi-way trees, all implemented from scratch with no external libraries.

The program builds the satellite hierarchy from their frequencies, encodes and decodes messages, finds the common ancestor of several satellites and computes the distance between two nodes. It was built as a Data Structures assignment.

## Data structures and algorithms

### Data structures

The tree built for the satellites `5 A`, `9 B`, `12 C`, `13 D`, `16 E`:

```text
                 55-CDABE
               0/        \1
           25-CD          30-ABE
          0/   \1        0/    \1
       12-C    13-D   14-AB    16-E
                     0/   \1
                   5-A    9-B
```

| Structure | Where it is used | Why |
| --- | --- | --- |
| Min-heap, in an array (`PriorityQueue`) | picking the two satellites with the lowest frequency | O(log N) extraction and insertion |
| Huffman binary tree (`Satellite`) | the satellite hierarchy | frequent satellites get shorter codes; no code is a prefix of another |
| Multi-way tree (`MultiWayNode`) | networks attached to a node of the Huffman tree | a node can have any number of children; the parent link also allows moving up the tree |
| Code table (`SatelliteCode`) | message encoding | codes are generated once, then only looked up |
| Explicit stack, in an array | finding a node in the Huffman tree | depth-first traversal without recursion |

### Algorithms

- **Huffman construction (greedy).** The two smallest nodes are repeatedly extracted and joined under a parent with the summed frequency and concatenated name, until only the root is left. Equal frequencies are ordered alphabetically.
- **O(N) heap construction.** `buildMinHeap` applies `minHeapify` from the last parent up to the root.
- **Level-order traversal (BFS).** The tree is printed level by level using two arrays: the current level and the next one.
- **Encoding (DFS).** The path from the root to a leaf gives the satellite's code: `0` for left, `1` for right.
- **Decoding.** Each bit moves one level down the tree. At a leaf, the name is printed and the walk restarts from the root.
- **Lowest common ancestor (LCA).** The path from the root to each satellite is found, then the last node shared by all paths.
- **Distance between two nodes.** The common prefix is removed from the two paths and the remaining edges are added up. Paths can cross from the Huffman tree into the multi-way trees.

### Complexity

| Operation | Time | Dominant step |
| --- | --- | --- |
| Building the Huffman tree | O(N log N) | heap extractions and insertions |
| Level-order printing | O(N) | visiting every node |
| Decoding a message | O(B) | one step in the tree per bit |
| Encoding | O(N · h + K · N) | generating the codes and linear search in the table |
| LCA of K satellites | O(K · N) | one DFS traversal per satellite |
| Distance between two nodes | O(N + M) | two DFS traversals |

N = number of satellites, M = number of nodes in the multi-way trees, B = number of bits, K = number of requested satellites, h = height of the tree. The cost of comparing and copying names is not included.

## Features

| Option | Task |
| --- | --- |
| `-c1` | builds the Huffman tree and prints it level by level |
| `-c2` | decodes binary messages |
| `-c3` | encodes a list of satellites |
| `-c4` | finds the lowest common ancestor of several satellites |
| `-c5` | attaches multi-way trees and computes the distance between two nodes |

## Project structure

| File | Purpose |
| --- | --- |
| `tema2.c` | full source code |
| `Makefile` | build and clean rules |
| `README.md` | project documentation |

## Build and run

You need `gcc` and `make`. The code uses a nested function, a GNU C extension, so it does not compile with `clang`.

```bash
git clone https://github.com/kaannasurla/Astro-Tree.git
cd Astro-Tree
make build
./tema2 -c1 data.in data.out
```

The general form is `./tema2 -c<1-5> <input file> <output file>`. `make clean` deletes the executable.

> **Note:** `make run` starts the program without arguments and ends with an error. Run `./tema2` directly, as shown above.

## Input format

Every task starts with the list of satellites:

```text
<number of satellites>
<frequency> <name>
...
```

There can be at most 100 satellites. Names cannot contain spaces, and frequencies are non-negative integers.

The list is followed by the data specific to each task:

| Option | Additional data |
| --- | --- |
| `-c1` | – |
| `-c2` | the number of messages, then one binary message per line |
| `-c3` | the number of satellites to encode, then their names |
| `-c4` | the number of satellites, then one name per line |
| `-c5` | the multi-way trees, then the names of the two nodes |

Messages, satellites to encode and satellites given to `-c4` are limited to 100 each. A binary message can have at most 999 characters.

For `-c5`, the format is:

```text
<number of multi-way trees>
<Huffman node the tree is attached to>
<frequency> <root name>
<number of parent nodes>
<parent name> <number of children>
<frequency> <child name>
...
<first node> <second node>
```

## Examples

All examples use the satellites in the diagram above, so the input files start with:

```text
5
5 A
9 B
12 C
13 D
16 E
```

### `-c1`: level-order printing

```text
55-CDABE
25-CD 30-ABE
12-C 13-D 14-AB 16-E
5-A 9-B
```

### `-c2`: decoding

Additional data:

```text
2
000111
10011
```

Result, preceded by an empty line in the file:

```text
C D E
A E
```

If a message contains a character other than `0` and `1`, `INVALID` is printed.

### `-c3`: encoding

Additional data:

```text
3
C
E
A
```

Result (`00` + `11` + `100`):

```text
0011100
```

### `-c4`: common ancestor

Additional data:

```text
2
A
E
```

Result:

```text
ABE
```

If a satellite does not exist, `NOT FOUND` is printed.

### `-c5`: distance between two nodes

Additional data:

```text
2
A
7 P
1
P 2
3 Q
4 R
C
6 X
1
X 1
2 Y
Q Y
```

Result:

```text
9
```

The path has 9 edges: `Q → P → A → AB → ABE → CDABE → CD → C → X → Y`. If either node does not exist, `NOT FOUND` is printed.
