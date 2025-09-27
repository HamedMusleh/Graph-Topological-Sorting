/* NAME : HAMED AHMAD MUSLEH
   ID : 1221036
   LECTURE SECTION : 5 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAX_Building 1000
typedef struct node *list;
struct node
{
    int inOrder;
    char Course[20];
    list next;
    int stats; // 0 not visited , 1 visited
};
int sizeGraph = 0;
int checkFile = 0;
int checkFile2 = 0;
typedef struct node1 *Graph;
typedef struct node1 *Vertex;
struct node1
{
    char Building[20];
    char path[20];
    Vertex NextBuilding;
    int stats; // 0 not visited , 1 visited
    int Cost;
};

typedef struct
{
    Graph *data;
    int capacity;
    int size;
    char Building[20];

} MinHeap;

list makeEmpty(list l)
{
    l = (list)malloc(sizeof(struct node));
    if (l == NULL)
    {
        printf("out of the memory");
    }
    l->next = NULL;
    l->inOrder = 0;
    l->stats = 0;
    return l;
}

Graph makeEmptyGraph(Graph graph)
{
    graph = (Graph)malloc(sizeof(struct node1)); // Allocate memory for the Graph structure
    if (graph == NULL)                           // Check if graph Allocated in memory
        printf("Out of space");

    graph->NextBuilding = NULL; // Set the Next pointer of the Graph to NULL

    return graph; // Return the created Graph
}

MinHeap *createMinHeap(int capacity)
{
    MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));
    heap->capacity = capacity;
    heap->size = 0;
    heap->data = (Graph *)malloc(capacity * sizeof(Graph));
    return heap;
}

void swap(Graph a, Graph b)
{
    Graph temp = (Graph)malloc(sizeof(struct node1));
    temp->Cost = a->Cost;
    strncpy(temp->Building, a->Building, sizeof(temp->Building));
    a->Cost = b->Cost;
    strncpy(a->Building, b->Building, sizeof(a->Building));
    b->Cost = temp->Cost;
    strncpy(b->Building, temp->Building, sizeof(b->Building));
}

void heapifyUp(MinHeap *heap, int index)
{
    int parent = (index - 1) / 2;
    if (parent >= 0 && heap->data[index]->Cost < heap->data[parent]->Cost)
    {
        swap(heap->data[index], heap->data[parent]);
        heapifyUp(heap, parent);
    }
}

void insert(MinHeap *heap, Graph g)
{
    if (heap->size == heap->capacity)
    {
        printf("Heap is full. Cannot insert any more elements.\n");
        return;
    }
    heap->data[heap->size] = g;
    heapifyUp(heap, heap->size);
    heap->size++;
}

void heapifyDown(MinHeap *heap, int index)
{
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    int smallest = 0;

    if (left < heap->size && heap->data[left]->Cost < heap->data[smallest]->Cost)
        smallest = left;

    if (right < heap->size && heap->data[right]->Cost < heap->data[smallest]->Cost)
        smallest = right;

    if (smallest)
    {
        swap(heap->data[index], heap->data[smallest]);
        heapifyDown(heap, smallest);
    }
}

Graph getMin(MinHeap *heap)
{
    if (heap->size == 0)
    {
        printf("Heap is empty. Cannot extract minimum element.\n");
        return NULL;
    }
    Graph min = heap->data[0];
    heap->data[0] = heap->data[heap->size - 1];
    heap->size--;
    heapifyDown(heap, 0);
    return min;
}

void insertToGraph(char *Building, Graph GraphBuilding)
{
    Graph temp;
    temp = GraphBuilding;
    while (temp->NextBuilding != NULL && strcmp(Building, temp->NextBuilding->Building) != 0)
        temp = temp->NextBuilding;
    if (temp->NextBuilding == NULL && strcmp(Building, temp->Building) != 0)
    {
        Graph g = (Graph)malloc(sizeof(struct node1));
        strncpy(g->Building, Building, sizeof(g->Building));
        g->NextBuilding = temp->NextBuilding;
        temp->NextBuilding = g;
    }
}

void cut_Building(char *strB, Graph GraphBuilding)
{
    char *FirstBuilding, *SecondBuilding, *COST;
    FirstBuilding = strtok(strB, "#");
    SecondBuilding = strtok(NULL, "#");
    COST = strtok(NULL, "#");
    int res = atoi(COST);
    if (res < 0)
    {
        printf("There is a cost in Negative Between %s and %s , Will take the absolute Value\n", FirstBuilding, SecondBuilding);
    }
    if (GraphBuilding == NULL)
    {
        printf("Full memo\n");
        return;
    }
    if (GraphBuilding->NextBuilding == NULL)
    {
        Graph g = (Graph)malloc(sizeof(struct node1));
        g->NextBuilding = NULL;
        GraphBuilding->NextBuilding = g;
        strncpy(g->Building, FirstBuilding, sizeof(g->Building));
    }
    insertToGraph(FirstBuilding, GraphBuilding);
    insertToGraph(SecondBuilding, GraphBuilding);
}

void cut_courses(char *str, list l)
{
    int j = 0;
    char *token = strtok(str, "#");
    while (token != NULL)
    {
        if (l->next == NULL)
        {
            list temp = (list)malloc(sizeof(struct node));
            strncpy(temp->Course, token, sizeof(temp->Course));
            temp->next = NULL;
            l->next = temp;
            token = strtok(NULL, "#");
            continue;
        }
        list temp;
        temp = l;
        while (temp->next != NULL)
        {
            temp = temp->next;
            if (strcmp(temp->Course, token) == 0)
            {
                j++;
                break;
            }
        }
        if (j == 1)
        {
            token = strtok(NULL, "#");
            continue;
        }
        list ptr = (list)malloc(sizeof(struct node));
        strncpy(ptr->Course, token, sizeof(ptr->Course));
        ptr->next = temp->next;
        temp->next = ptr;
        token = strtok(NULL, "#");
    }
}

int sizeOfArray(list l)
{
    int i = 0;
    list temp;
    temp = l;
    while (temp->next != NULL)
    {
        temp = temp->next;
        i++;
    }
    return i;
}

int sizeOfGraph(Graph GraphBuilding)
{
    int i = 0;
    Graph temp;
    temp = GraphBuilding;
    while (temp->NextBuilding != NULL)
    {
        temp = temp->NextBuilding;
        i++;
    }
    return i;
}

void makeListDijkstra(char *line, Graph listDijkstra[], int size)
{
    char *First, *Second, *cost;
    First = strtok(line, "#");
    Second = strtok(NULL, "#");
    cost = strtok(NULL, "");
    int Cost = atoi(cost);
    if (Cost < 0)
        Cost = abs(Cost);
    for (int i = 0; i < size; i++)
    {
        if (strcmp(listDijkstra[i]->Building, First) == 0)
        {
            Graph g = (Graph)malloc(sizeof(struct node1));
            g->NextBuilding = listDijkstra[i]->NextBuilding;
            listDijkstra[i]->NextBuilding = g;
            strncpy(g->Building, Second, sizeof(g->Building));
            g->Cost = Cost;
        }
        if (strcmp(listDijkstra[i]->Building, Second) == 0)
        {
            Graph g = (Graph)malloc(sizeof(struct node1));
            g->NextBuilding = listDijkstra[i]->NextBuilding;
            listDijkstra[i]->NextBuilding = g;
            strncpy(g->Building, First, sizeof(g->Building));
            g->Cost = Cost;
        }
    }
}

void CheckCycle(list Topological[] , char *course,char *Pcourse , int size)
{
    list temp;
    for(int i = 0 ; i < size ; i++)
    {
        if(strcmp(Topological[i]->Course,course) == 0)
        {
            temp = Topological[i];
            while (temp->next != NULL)
            {
                temp = temp->next;
                if(strcmp(temp->Course,Pcourse) == 0)
                {
                    printf("There is Cycle \n");
                    exit(1);
                }
            }
        }
    }
}

void makeTopological(char *line, list Topological[], size_t size)
{
    char *c1, *c2, *c3;
    c1 = strtok(line, "#");
    c2 = strtok(NULL, "#");
    c3 = strtok(NULL, "");
    if (c3 == NULL)
    {
        for (size_t i = 0; i < size; i++)
        {
            if (strcmp(Topological[i]->Course, c2) == 0)
            {
                list temp = (list)malloc(sizeof(struct node));
                strncpy(temp->Course, c1, sizeof(temp->Course));
                temp->next = Topological[i]->next;
                Topological[i]->next = temp;
            }
            if (strcmp(Topological[i]->Course, c1) == 0)
            {
                Topological[i]->inOrder++;
            }
        }
        return;
    }

    for (size_t i = 0; i < size; i++)
    {
        if (strcmp(Topological[i]->Course, c3) == 0)
        {
            list temp = (list)malloc(sizeof(struct node));
            strncpy(temp->Course, c1, sizeof(temp->Course));
            temp->next = Topological[i]->next;
            Topological[i]->next = temp;
        }
        if (strcmp(Topological[i]->Course, c1) == 0)
        {
            Topological[i]->inOrder++;
        }
        if (strcmp(Topological[i]->Course, c2) == 0)
        {
            list temp = (list)malloc(sizeof(struct node));
            strncpy(temp->Course, c1, sizeof(temp->Course));
            temp->next = Topological[i]->next;
            Topological[i]->next = temp;
        }
        if (strcmp(Topological[i]->Course, c1) == 0)
        {
            Topological[i]->inOrder++;
        }
    }
    list temp;
    for (size_t i = 0; i < size; i++)
    {
        temp = Topological[i];
        while (temp->next != NULL)
        {
            temp = temp->next;
            CheckCycle(Topological,temp->Course,Topological[i]->Course,size);
        }
    }
}

void DecreaseInOrder(list Topological[], list temp, int size)
{
    for (int i = 0; i < size; i++)
    {
        if (strcmp(Topological[i]->Course, temp->Course) == 0)
        {
            Topological[i]->inOrder--;
            return;
        }
    }
}

void SortTopological(list Topological[], int order, int size)
{
    if (Topological[order]->stats == 0)
    {
        list temp;
        temp = Topological[order];
        while (Topological[order]->next != NULL)
        {
            temp = temp->next;
            Topological[order]->next = temp->next;
            DecreaseInOrder(Topological, temp, size);
            free(temp);
            temp = Topological[order];
        }
    }
}

void add(char *Course, list linkedList)
{
    list temp;
    temp = linkedList;
    while (temp->next != NULL)
        temp = temp->next;
    list p = (list)malloc(sizeof(struct node));
    p->next = temp->next;
    temp->next = p;
    strncpy(p->Course, Course, sizeof(p->Course));
}

void printTopological(list linkedList)
{
    list temp;
    temp = linkedList->next;
    printf("%s", temp->Course);
    while (temp->next != NULL)
    {
        temp = temp->next;
        printf("->%s", temp->Course);
    }
    printf("\n");
}

void display()
{
    printf("\n1. Load the two files.\n");
    printf("2. Calculate the shortest distance between two buildings.\n");
    printf("3. Print the shortest route between two buildings and the total distance.\n");
    printf("4. Sort the courses using the topological sort.\n");
    printf("5. Print the sorted courses.\n");
    printf("6. Exit the application.\n");
}

Graph Find(Graph listDijkstra[], char *Building, int size)
{
    for (int i = 0; i < size; i++)
    {
        if (strcmp(listDijkstra[i]->Building, Building) == 0)
        {
            return listDijkstra[i];
        }
    }
    return NULL;
}

void editElement(MinHeap *heap, int newValue, Graph g)
{
    for (int i = 0; i < heap->size; i++)
    {
        if (strcmp(heap->data[i]->Building, g->Building) == 0)
        {
            heap->data[i]->Cost = newValue;
            heapifyUp(heap, heap->size - 1);
            break;
        }
    }
}

void DijkstraCalculate(Graph listDijkstra[], int size, char *Source, MinHeap *heap)
{
    Graph start = Find(listDijkstra, Source, size);
    start->Cost = 0;
    Graph temp;
    Graph temp2;
    temp2 = start;
    temp = start;
    while (temp->NextBuilding != NULL)
    {
        temp = temp->NextBuilding;
        while (temp2->NextBuilding != NULL)
        {
            temp2 = temp2->NextBuilding;
            insert(heap, temp2);
        }
        for (int i = 0; i < size; i++)
        {
            if (strcmp(temp->Building, listDijkstra[i]->Building) == 0)
            {
                listDijkstra[i]->Cost = start->Cost + temp->Cost;
                strcpy(listDijkstra[i]->path, start->Building);
            }
        }
    }
    temp = getMin(heap);
    Graph min = temp;
    for (int i = 0; i < size; i++)
    {
        if (strcmp(temp->Building, listDijkstra[i]->Building) == 0)
        {
            temp = listDijkstra[i];
            temp2 = listDijkstra[i];
            break;
        }
    }
    while (heap->size != 0)
    {
        while (temp->NextBuilding != NULL)
        {
            temp = temp->NextBuilding;
            if (Find(listDijkstra, temp->Building, size)->Cost == -1)
            {
                Find(listDijkstra, temp->Building, size)->Cost = temp2->Cost + temp->Cost;
                Graph g1 = (Graph)malloc(sizeof(struct node1));
                g1->Cost = temp2->Cost + temp->Cost;
                strncpy(g1->Building, temp->Building, sizeof(g1->Building));
                strncpy(Find(listDijkstra, temp->Building, size)->path, min->Building, sizeof(Find(listDijkstra, temp->Building, size)->path));
                insert(heap, g1);
            }
            else if (Find(listDijkstra, temp->Building, size)->Cost > temp->Cost + temp2->Cost)
            {
                Find(listDijkstra, temp->Building, size)->Cost = temp->Cost + temp2->Cost;
                editElement(heap, Find(listDijkstra, temp->Building, size)->Cost, Find(listDijkstra, temp->Building, size));
                strncpy(Find(listDijkstra, temp->Building, size)->path, min->Building, sizeof(Find(listDijkstra, temp->Building, size)->path));
            }
        }
        temp = getMin(heap);
        min = temp;
        for (int i = 0; i < size; i++)
        {
            if (strcmp(temp->Building, listDijkstra[i]->Building) == 0)
            {
                temp = listDijkstra[i];
                temp2 = listDijkstra[i];
                break;
            }
        }
    }
}

void DeleteRoute(list Dijkstra)
{
    list temp;
    while (Dijkstra->next != NULL)
    {
        temp = Dijkstra->next;
        Dijkstra->next = Dijkstra->next->next;
        free(temp);
    }
}

void PrintTheRoute(Graph listDijkstra[], list Dijkstra, int size, char *start, char *final)
{
    int x = 0;
    list ptr = (list)malloc(sizeof(struct node));
    ptr->next = Dijkstra->next;
    Dijkstra->next = ptr;
    strncpy(ptr->Course, final, sizeof(ptr->Course));
    for (int i = 0; i < size; i++)
    {
        if (strcmp(listDijkstra[i]->Building, final) == 0)
        {
            x = listDijkstra[i]->Cost;
            printf("\nThe Total Distance = %d", listDijkstra[i]->Cost);
            printf("\n");
            break;
        }
    }
    for (int i = 0; i < size; i++)
    {
        listDijkstra[i]->stats = 0;
    }
    if (x == 0)
    {
        printf("You AlReady in The Source %s :)\n", start);
        DeleteRoute(Dijkstra);
        return;
    }
    if (x == -1)
    {
        printf("There is no Path to %s :)\n", start);
        DeleteRoute(Dijkstra);
        return;
    }
    printf("\nThe Rout is :-\n");
    for (int i = 0; i < size; i++)
    {
        if (strcmp(listDijkstra[i]->Building, final) == 0 && listDijkstra[i]->stats == 0)
        {
            list temp = (list)malloc(sizeof(struct node));
            strncpy(temp->Course, listDijkstra[i]->path, sizeof(temp->Course));
            temp->next = Dijkstra->next;
            Dijkstra->next = temp;
            strncpy(final, listDijkstra[i]->path, 20);
            listDijkstra[i]->stats = 1;
            i = -1;
        }
        if (strcmp(final, start) == 0)
        {
            break;
        }
    }
    printf("\n");

    list l;
    l = Dijkstra->next;
    if (l->next != NULL)
        printf("%s", l->Course);
    while (l->next != NULL)
    {
        l = l->next;
        printf(" ==> %s", l->Course);
    }
    DeleteRoute(Dijkstra);
    printf("\n\n");
}

int main()
{
    FILE *in1;
    FILE *in2;
    char str[500];
    char line[500][500];
    char lineB[500][500];
    char strB[500];
    int op;
    int dijkstra = -1;
    int x = 0;
    int y = 0;
    int sort = 0;
    list l = makeEmpty(NULL);
    list linkedList = makeEmpty(NULL);
    Graph GraphBuilding = makeEmptyGraph(NULL);
    printf("Enter The Operation\n\n");
    display();
    MinHeap *heap = createMinHeap(100);
    scanf("%d", &op);
    while (op != 1 && op != 6)
    {
        printf("\nYou Must Enter 1 to Load The information from File\n");
        scanf("%d", &op);
    }
    int size = 0;
    int load = 0;
    list ListRoute = makeEmpty(NULL);
    Graph listDijkstra[100];
    list Topological[100];
    while (op != 6)
    {
        char Source[20];
        char building[20];
        list temp;
        Graph tempGraph;
        switch (op)
        {
        case 1:
            load++;
            if (load == 1)
            {
                in2 = fopen("input_courses.txt", "r");
                while (fgets(str, sizeof(str), in2) != NULL)
                {
                    strncpy(line[x], str, 500);
                    str[strlen(str) - 1] = '\0';
                    cut_courses(str, l);
                    x++;
                    checkFile2 = 1;
                }
                size = sizeOfArray(l);
                for (int i = 0; i < size; i++)
                {
                    Topological[i] = makeEmpty(NULL);
                    strncpy(Topological[i]->Course, l->next->Course, sizeof(Topological[i]->Course));
                    temp = l->next;
                    l->next = temp->next;
                    free(temp);
                }
                //===========================================================File2=============================================================
                in1 = fopen("input_buildings.txt", "r");
                while (fgets(strB, sizeof(strB), in1) != NULL)
                {
                    strncpy(lineB[y], strB, 500);
                    strB[strlen(strB) - 1] = '\0';
                    cut_Building(strB, GraphBuilding);
                    y++;
                    checkFile = 1;
                }
                sizeGraph = sizeOfGraph(GraphBuilding);
                for (int i = 0; i < sizeGraph; i++)
                {
                    listDijkstra[i] = makeEmptyGraph(NULL);
                    listDijkstra[i]->stats = 0;
                    listDijkstra[i]->Cost = -1;
                    strcpy(listDijkstra[i]->path, "");
                    strncpy(listDijkstra[i]->Building, GraphBuilding->NextBuilding->Building, sizeof(listDijkstra[i]->Building));
                    tempGraph = GraphBuilding->NextBuilding;
                    GraphBuilding->NextBuilding = tempGraph->NextBuilding;
                    free(tempGraph);
                }
                for (int i = 0; i < y; i++)
                {
                    if (lineB[i][strlen(lineB[i]) - 1] == '\n')
                    {
                        lineB[i][strlen(lineB[i]) - 1] = '\0';
                    }
                    makeListDijkstra(lineB[i], listDijkstra, sizeGraph);
                }
            }
            break;
        case 2:
            if (checkFile == 1)
            {
                dijkstra = 1;
                printf("Enter The Source : ");
                getchar();
                gets(Source);
                if (Find(listDijkstra, Source, sizeGraph) == NULL)
                {
                    printf("\nThis Source dose not exist\n");
                    dijkstra = -1;
                    break;
                }
                printf("\nEnter the name of the building you want to go to : ");
                gets(building);
                if (Find(listDijkstra, building, sizeGraph) == NULL)
                {
                    printf("\nThis building dose not exist\n");
                    dijkstra = -1;
                    break;
                }
                DijkstraCalculate(listDijkstra, sizeGraph, Source, heap);
            }
            else
                printf("Error in File 1\n");
            break;
        case 3:
            if (checkFile == 1)
            {
                if (dijkstra == 1)
                {
                    PrintTheRoute(listDijkstra, ListRoute, sizeGraph, Source, building);
                }
                for (int i = 0; i < sizeGraph; i++)
                {
                    listDijkstra[i]->Cost = -1;
                }
                if (dijkstra == -1)
                {
                    printf("You Must insert The Source and Distance\n");
                    break;
                }
                if (dijkstra == 0)
                {
                    printf("\nit is the same path :)\n");
                    printf("Enter a New Route\n");
                    break;
                }
                dijkstra = 0;
            }
            else
                printf("Error in File 1\n");

            break;
        case 4:
            if (checkFile2 == 1)
            {
                sort++;
                if (sort == 1)
                {
                    for (int i = 0; i < x; i++)
                    {
                        if (line[i][strlen(line[i]) - 1] == '\n')
                        {
                            line[i][strlen(line[i]) - 1] = '\0';
                        }
                        makeTopological(line[i], Topological, size);
                    }
                    for (int i = 0; i < size; i++)
                    {
                        if (Topological[i]->inOrder == 0 && Topological[i]->stats == 0)
                        {
                            SortTopological(Topological, i, size);
                            add(Topological[i]->Course, linkedList);
                            Topological[i]->stats = 1;
                            i = -1;
                        }
                    }
                }
            }
            else
                printf("Error in File 2\n");
            break;
        case 5:
            if (checkFile2 == 1)
            {
                printf("The Topological Sort is :\n\n");
                printTopological(linkedList);
            }
            else
                printf("Error in File 2\n");

            break;
        default:
            break;
        }
        printf("\n\nEnter The Operation\n");
        display();
        scanf("%d", &op);
    }
    printf("\nThank you , GoodBye :) \n");
    return 0;
}
