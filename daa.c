/* ============================================================
 * Mini Project : Implementation and Analysis of Welsh–Powell
 *                Graph Coloring Algorithm using C
 * Algorithm    : Welsh–Powell Algorithm
 * Description  : Colors the vertices of a graph such that
 *                no two adjacent vertices have the same color.
 * ============================================================
 */

/* --- Include Necessary Header File --- */
#include <stdio.h>

#define MAX 20

/* --- Global Variables --- */
int graph[MAX][MAX];
int degree[MAX];
int color[MAX];
int order[MAX];
int vertices;

/* ============================================================
 * Function : calculateDegree()
 * Purpose  : Calculates the degree of each vertex.
 * ============================================================
 */
void calculateDegree()
{
    for(int i = 0; i < vertices; i++)
    {
        degree[i] = 0;

        for(int j = 0; j < vertices; j++)
        {
            if(graph[i][j] == 1)
                degree[i]++;
        }
    }
}

/* ============================================================
 * Function : sortVertices()
 * Purpose  : Sorts vertices in descending order of degree.
 * ============================================================
 */
void sortVertices()
{
    for(int i = 0; i < vertices; i++)
        order[i] = i;

    for(int i = 0; i < vertices - 1; i++)
    {
        for(int j = i + 1; j < vertices; j++)
        {
            if(degree[order[i]] < degree[order[j]])
            {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }
}

/* ============================================================
 * Function : welshPowell()
 * Purpose  : Performs graph coloring using the
 *            Welsh–Powell Algorithm.
 * ============================================================
 */
void welshPowell()
{
    int currentColor = 0;

    /* Initialize all vertices as uncolored */
    for(int i = 0; i < vertices; i++)
        color[i] = 0;

    /* Assign colors to vertices */
    for(int i = 0; i < vertices; i++)
    {
        int v = order[i];

        if(color[v] == 0)
        {
            currentColor++;
            color[v] = currentColor;

            for(int j = i + 1; j < vertices; j++)
            {
                int u = order[j];

                if(color[u] == 0)
                {
                    int canColor = 1;

                    for(int k = 0; k < vertices; k++)
                    {
                        if(graph[u][k] == 1 &&
                           color[k] == currentColor)
                        {
                            canColor = 0;
                            break;
                        }
                    }

                    if(canColor)
                        color[u] = currentColor;
                }
            }
        }
    }

    /* Display coloring result */
    printf("\nVertex Colors:\n");

    for(int i = 0; i < vertices; i++)
    {
        printf("Vertex %d --> Color %d\n",
               i + 1, color[i]);
    }

    printf("\nTotal Colors Used = %d\n",
           currentColor);
}

/* ============================================================
 * Main Function
 * ============================================================
 */
int main()
{
    /* Read number of vertices */
    printf("Enter number of vertices: ");
    scanf("%d", &vertices);

    /* Read adjacency matrix */
    printf("Enter adjacency matrix:\n");

    for(int i = 0; i < vertices; i++)
    {
        for(int j = 0; j < vertices; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }

    /* Step 1: Calculate degrees */
    calculateDegree();

    /* Step 2: Sort vertices */
    sortVertices();

    /* Step 3–6: Apply Welsh–Powell coloring */
    welshPowell();

    return 0;
}
