```python
import sys
import random
from sys import getsizeof

def print_stack(stack):
    print("스택 상태:", stack)

def print_queue(queue):
    print("큐 상태:", list(queue))

class AdjMatrixGraph:
    def __init__(self, n):
        self.n = n
        self.matrix = [[0]*n for _ in range(n)]
        self.insert_delete_cmp = 0
        self.connection_cmp = 0
        self.adj_list_print_cmp = 0
        
    def insert_edge(self, u, v):
        self.insert_delete_cmp += 1
        if self.matrix[u][v] == 0:
            self.matrix[u][v] = 1
            self.matrix[v][u] = 1
    
    def delete_edge(self, u, v):
        self.insert_delete_cmp += 1
        if self.matrix[u][v] == 1:
            self.matrix[u][v] = 0
            self.matrix[v][u] = 0
            
    def is_connected(self, u, v):
        self.connection_cmp += 1
        return self.matrix[u][v] == 1
    
    def print_adjacent(self, u):
        adj_nodes = []
        for v in range(self.n):
            self.adj_list_print_cmp += 1
            if self.matrix[u][v] == 1:
                adj_nodes.append(v)
        print(f"{u}노드 인접 노드: {adj_nodes}")
        return adj_nodes
    
    def memory_usage(self):
        size = getsizeof(self.matrix)
        for row in self.matrix:
            size += getsizeof(row)
            size += sum(getsizeof(x) for x in row)
        return size

class AdjListGraph:
    def __init__(self, n):
        self.n = n
        self.adj = [[] for _ in range(n)]
        self.insert_delete_cmp = 0
        self.connection_cmp = 0
        self.adj_list_print_cmp = 0
        
    def insert_edge(self, u, v):
        self.insert_delete_cmp += 1
        if v not in self.adj[u]:
            self.adj[u].append(v)
        self.insert_delete_cmp += 1
        if u not in self.adj[v]:
            self.adj[v].append(u)
    
    def delete_edge(self, u, v):
        self.insert_delete_cmp += 1
        if v in self.adj[u]:
            self.adj[u].remove(v)
        self.insert_delete_cmp += 1
        if u in self.adj[v]:
            self.adj[v].remove(u)
            
    def is_connected(self, u, v):
        comp = 0
        for node in self.adj[u]:
            comp += 1
            if node == v:
                self.connection_cmp += comp
                return True
        self.connection_cmp += comp
        return False
    
    def print_adjacent(self, u):
        self.adj_list_print_cmp += len(self.adj[u])
        print(f"{u}노드 인접 노드: {self.adj[u]}")
        return self.adj[u]
    
    def memory_usage(self):
        size = getsizeof(self.adj)
        for l in self.adj:
            size += getsizeof(l)
            for x in l:
                size += getsizeof(x)
        return size

def generate_random_edges(n, edge_count):
    edges = set()
    while len(edges) < edge_count:
        u = random.randint(0, n-1)
        v = random.randint(0, n-1)
        if u != v:
            edge = tuple(sorted((u,v)))
            if edge not in edges:
                edges.add(edge)
    return list(edges)

def dfs_explicit_stack(graph, start):
    visited = [False] * graph.n
    stack = [start]
    while stack:
        print_stack(stack)
        curr = stack.pop()
        if not visited[curr]:
            visited[curr] = True
            print(f"방문한 정점: {curr}")
            adj_nodes = graph.print_adjacent(curr)
            for node in reversed(adj_nodes):
                if not visited[node]:
                    stack.append(node)

def test_case(n, edge_count, graph_type, graph_repr):
    print(f"\n== 케이스: {graph_type} 그래프 - 인접 {graph_repr} ==")
    edges = generate_random_edges(n, edge_count)
    if graph_repr == "matrix":
        g = AdjMatrixGraph(n)
    else:
        g = AdjListGraph(n)
    for u,v in edges:
        g.insert_edge(u,v)
    mem = g.memory_usage()
    if edges:
        u,v = edges[0]
        g.delete_edge(u,v)
        g.insert_edge(u,v)
    for _ in range(10):
        a = random.randint(0,n-1)
        b = random.randint(0,n-1)
        g.is_connected(a,b)
    target_nodes = random.sample(range(n), 5)
    for t in target_nodes:
        g.print_adjacent(t)
    print("== DFS 방문 순서 및 스택 상태 출력 ==")
    dfs_explicit_stack(g, 0)
    print(f"메모리: {mem} Bytes")
    print(f"간선 삽입/삭제 비교: {g.insert_delete_cmp}번")
    print(f"두 정점 연결 여부 비교: {g.connection_cmp}번")
    print(f"특정 노드 인접 노드 출력 비교: {g.adj_list_print_cmp}번")


random.seed(42)
n = 100
sparse_edges = 100
dense_edges = 4000
test_case(n, sparse_edges, "희소", "matrix")
test_case(n, sparse_edges, "희소", "list")
test_case(n, dense_edges, "밀집", "matrix")
test_case(n, dense_edges, "밀집", "list")
```