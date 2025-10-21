/* POTOROACA Alexis - 315 CC */

1. Acest program in C construieste un arbore Huffman si ofera mai multe functionalitati legate de codificare si decodificare. 
Comenzile posibile sunt:

- -c1: Afiseaza nodurile arborelui Huffman, nivel cu nivel.
- -c2: Decodeaza coduri binare in nume (frunze).
- -c3: Codifica o lista de nume folosind arborele Huffman.
- -c4: Gaseste cel mai mic stramos comun pentru un grup de noduri.

Este folosit un min-heap pentru a construi arborele, iar nodurile sunt sortate dupa frecventa si numele virtual (un sir generat din numele frunzelor).

2. Descriere functii:

    - createNode: Creeaza un nod cu frecventa, nume si ID dat. Nodul este frunza (nu are copii).

    - swap:
    Interschimba doua noduri (folosit in heap).

    freeTree:
    Elibereaza recursiv memoria arborelui Huffman.

    - freeHeap:
    Elibereaza memoria pentru structura heap.

    - generateVirtualName: Genereaza un "nume virtual" pentru un nod: daca e frunza, returneaza numele real; daca e nod intern, concateneaza numele virtual ale copiilor in ordine lexicografica (sau dupa frecventa daca sunt diferite).

    - compareNodes: Compara doua noduri pentru heap: mai intai dupa frecventa, apoi dupa numele virtual.

    - createMinHeap: Creeaza un min-heap gol, cu capacitate data.

    - heapifyUp / heapifyDown: Mentine proprietatea de heap dupa inserare sau extragere.

    - insertHeap: Insereaza un nod in heap si face heapify.

    - extractMin: Scoate nodul cu frecventa minima din heap.

    - buildHuffmanTree: Construieste arborele Huffman din nodurile frunza. Foloseste heap pentru a combina cele mai mici doua noduri pana ramane unul singur (radacina).

    - treeDepth: Calculeaza adancimea maxima a arborelui (folosit in -c1).
    
    - collectLevelNodes: Aduna toate nodurile aflate pe un anumit nivel in arbore.

    - printLevel: Afiseaza nodurile de pe un anumit nivel (folosit in -c1), sortate dupa frecventa si nume virtual.

    - parcurgere_binara: Decodeaza un sir de biti in nume (frunze) parcurgand arborele de la radacina. Folosit in -c2.

    - getCodeForName: Gaseste codul Huffman pentru un anumit nume (parcurgere recursiva). Folosit in -c3.

    - parcurgere_binara_reversed: Citeste o lista de nume si afiseaza codurile Huffman corespunzatoare. Folosit in -c3.

    - findLCA: Gaseste cel mai mic stramos comun pentru doua noduri (LCA). Parcurge recursiv arborele.

    - findLCAForMultiple: Gaseste LCA pentru mai multe noduri (folosind findLCA in bucla). Folosit in -c4.

    - findNodeByName: Cauta un nod frunza dupa nume in arbore.

3. Precizari extra:

    - Codul gestioneaza toate cele 4 cerinte: afisare niveluri, codificare, decodificare si detectarea erorilor (prin LCA).
    - In caz de erori (fisiere lipsa sau formate gresite), programul afiseaza mesaje corespunzatoare.
    - Dupa terminarea executiei, memoria este eliberata complet.
    - Programul nu foloseste librarii externe si este compatibil cu compilatoare standard C (gcc, clang etc).

