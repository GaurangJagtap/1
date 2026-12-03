/*
Question 49:
A communication network consists of 10 routers connected through multiple
communication links. Each link has a different transmission cost and delay.
Develop an ACO-based network routing system to identify an efficient path between a
source router and a destination router.
Requirements:
- Represent routers as graph nodes.
- Define link costs and connectivity.
- Initialize pheromone levels on network links.
- Define heuristic information based on link cost.
- Implement ant-based route selection.
- Update pheromone levels based on successful paths.
- Identify the path with minimum routing cost.
Expected output: Optimized network path and total routing cost.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N_R49 10
#define N_ANTS49 30
#define ITER49 80
#define ALPHA49 1.0
#define BETA49 2.0
#define RHO49 0.4
#define Q49 100.0

static int link_cost[N_R49][N_R49] = {
    {0, 4, 6, 0, 0, 0, 0, 0, 0, 0},
    {4, 0, 2, 7, 5, 0, 0, 0, 0, 0},
    {6, 2, 0, 0, 3, 8, 0, 0, 0, 0},
    {0, 7, 0, 0, 2, 0, 6, 0, 0, 0},
    {0, 5, 3, 2, 0, 4, 5, 7, 0, 0},
    {0, 0, 8, 0, 4, 0, 0, 3, 6, 0},
    {0, 0, 0, 6, 5, 0, 0, 2, 0, 5},
    {0, 0, 0, 0, 7, 3, 2, 0, 4, 3},
    {0, 0, 0, 0, 0, 6, 0, 4, 0, 4},
    {0, 0, 0, 0, 0, 0, 5, 3, 4, 0}
};

static int link_delay[N_R49][N_R49] = {
    {0, 2, 4, 0, 0, 0, 0, 0, 0, 0},
    {2, 0, 1, 5, 3, 0, 0, 0, 0, 0},
    {4, 1, 0, 0, 2, 6, 0, 0, 0, 0},
    {0, 5, 0, 0, 2, 0, 4, 0, 0, 0},
    {0, 3, 2, 2, 0, 3, 3, 5, 0, 0},
    {0, 0, 6, 0, 3, 0, 0, 2, 4, 0},
    {0, 0, 0, 4, 3, 0, 0, 1, 0, 4},
    {0, 0, 0, 0, 5, 2, 1, 0, 3, 2},
    {0, 0, 0, 0, 0, 4, 0, 3, 0, 3},
    {0, 0, 0, 0, 0, 0, 4, 2, 3, 0}
};

static double tau49[N_R49][N_R49];

static double rand01_49(void) {
    return (double)rand() / (double)RAND_MAX;
}

int main(void) {
    srand(49);
    for (int i = 0; i < N_R49; i++)
        for (int j = 0; j < N_R49; j++)
            tau49[i][j] = (link_cost[i][j] > 0) ? 1.0 : 0.0;

    int src = 0, dst = 9;
    int best_path[N_R49], best_len = 0, best_cost = 999999, best_delay = 0;

    for (int it = 0; it < ITER49; it++) {
        int paths[N_ANTS49][N_R49], plen[N_ANTS49];
        int pcost[N_ANTS49];

        for (int a = 0; a < N_ANTS49; a++) {
            int vis[N_R49] = {0}, cur = src, len = 0, csum = 0, dsum = 0;
            vis[cur] = 1;
            paths[a][len++] = cur;

            while (cur != dst && len < N_R49) {
                double probs[N_R49], sum = 0.0;
                for (int nb = 0; nb < N_R49; nb++) {
                    if (link_cost[cur][nb] > 0 && !vis[nb]) {
                        double eta = 1.0 / (double)link_cost[cur][nb];
                        probs[nb] = pow(tau49[cur][nb], ALPHA49) * pow(eta, BETA49);
                        sum += probs[nb];
                    } else {
                        probs[nb] = 0.0;
                    }
                }
                if (sum <= 0.0) break;
                double r = rand01_49() * sum, acc = 0.0;
                int nxt = -1;
                for (int nb = 0; nb < N_R49; nb++) {
                    if (probs[nb] > 0.0) {
                        acc += probs[nb];
                        if (acc >= r) { nxt = nb; break; }
                    }
                }
                if (nxt == -1) {
                    for (int nb = 0; nb < N_R49; nb++)
                        if (probs[nb] > 0.0) { nxt = nb; break; }
                }
                csum += link_cost[cur][nxt];
                dsum += link_delay[cur][nxt];
                cur = nxt;
                vis[cur] = 1;
                paths[a][len++] = cur;
            }

            if (cur == dst) {
                plen[a] = len; pcost[a] = csum;
                if (csum < best_cost) {
                    best_cost = csum; best_delay = dsum; best_len = len;
                    for (int k = 0; k < len; k++) best_path[k] = paths[a][k];
                }
            } else {
                plen[a] = 0; pcost[a] = 999999;
            }
        }

        for (int i = 0; i < N_R49; i++)
            for (int j = 0; j < N_R49; j++)
                tau49[i][j] *= (1.0 - RHO49);

        for (int a = 0; a < N_ANTS49; a++) {
            if (plen[a] > 0) {
                double dep = Q49 / (double)pcost[a];
                for (int k = 0; k < plen[a] - 1; k++) {
                    int u = paths[a][k], v = paths[a][k + 1];
                    tau49[u][v] += dep;
                    tau49[v][u] += dep;
                }
            }
        }
    }

    printf("=== Q49: ACO-Based Network Routing System ===\n");
    printf("Source: R%d -> Destination: R%d\n\n", src, dst);
    printf("Optimized Network Path: ");
    for (int i = 0; i < best_len; i++)
        printf("R%d%s", best_path[i], (i + 1 < best_len) ? " -> " : "\n");
    printf("Minimum Total Routing Cost: %d (Total Link Delay: %d ms)\n", best_cost, best_delay);
    return 0;
}
