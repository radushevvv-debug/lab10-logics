#ifndef LAB10_GRAPH_HPP
#define LAB10_GRAPH_HPP

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using Matrix = std::vector<std::vector<int>>;
using Distance = long long;
using Distances = std::vector<Distance>;
using DistanceMatrix = std::vector<Distances>;

constexpr Distance INF = std::numeric_limits<Distance>::max();

template <class Number>
bool read_number(const char* prompt, Number& value)
{
    std::cout << prompt;
    std::string line;

    if (!std::getline(std::cin, line)) {
        return false;
    }

    std::istringstream input(line);
    char extra;
    return (input >> value) && !(input >> extra);
}

inline std::mt19937 create_rng()
{
    auto timestamp = static_cast<std::uint64_t>(
        std::chrono::system_clock::now().time_since_epoch().count());

    std::seed_seq seed{
        static_cast<std::uint32_t>(timestamp),
        static_cast<std::uint32_t>(timestamp >> 32)
    };

    return std::mt19937(seed);
}

inline bool read_parameters(int& n, double& probability)
{
    if (!read_number("Enter the number of vertices: ", n) || n <= 0) {
        std::cerr << "Enter a positive integer.\n";
        return false;
    }

    if (!read_number("Enter edge probability (0-100%): ", probability) ||
        !(probability >= 0.0 && probability <= 100.0)) {
        std::cerr << "Enter a probability from 0 to 100.\n";
        return false;
    }

    return true;
}

inline bool read_start(int n, int& start)
{
    if (!read_number("Enter the starting vertex: ", start) ||
        start < 1 || start > n) {
        std::cerr << "Enter a vertex from 1 to " << n << ".\n";
        return false;
    }

    --start;
    return true;
}

inline Matrix generate_graph(int n, double probability, bool weighted,
                             bool directed, std::mt19937& rng)
{
    Matrix matrix(n, std::vector<int>(n, 0));
    std::bernoulli_distribution has_edge(probability / 100.0);
    std::uniform_int_distribution<int> weights(1, 10);

    for (int i = 0; i < n; ++i) {
        for (int j = directed ? 0 : i + 1; j < n; ++j) {
            if (i == j || !has_edge(rng)) {
                continue;
            }

            int weight = weighted ? weights(rng) : 1;

            matrix[i][j] = weight;

            if (!directed) {
                matrix[j][i] = weight;
            }
        }
    }

    return matrix;
}

template <class Value>
void print_matrix(const char* title,
                  const std::vector<std::vector<Value>>& matrix)
{
    int n = static_cast<int>(matrix.size());

    std::cout << '\n' << title << ":\n" << std::setw(6) << "";

    for (int j = 0; j < n; ++j) {
        std::cout << std::setw(6) << j + 1;
    }

    std::cout << '\n';

    for (int i = 0; i < n; ++i) {
        std::cout << std::setw(6) << i + 1;

        for (Value value : matrix[i]) {
            std::cout << std::setw(6) << value;
        }

        std::cout << '\n';
    }
}

inline void print_graph(const Matrix& matrix, bool weighted, bool directed)
{
    std::cout << '\n' << (weighted ? "Weighted" : "Unweighted")
              << ' ' << (directed ? "directed" : "undirected")
              << " graph\n";

    print_matrix("Adjacency matrix", matrix);
}

inline Distances shortest_distances(const Matrix& matrix, int start)
{
    int n = static_cast<int>(matrix.size());
    Distances distance(n, -1);
    std::vector<char> in_queue(n, 0);
    std::queue<int> queue;

    distance[start] = 0;
    queue.push(start);
    in_queue[start] = 1;

    while (!queue.empty()) {
        int vertex = queue.front();
        queue.pop();
        in_queue[vertex] = 0;

        for (int neighbor = 0; neighbor < n; ++neighbor) {
            int weight = matrix[vertex][neighbor];

            if (weight <= 0) {
                continue;
            }

            Distance new_distance = distance[vertex] + weight;

            if (distance[neighbor] == -1 ||
                new_distance < distance[neighbor]) {
                distance[neighbor] = new_distance;

                if (!in_queue[neighbor]) {
                    queue.push(neighbor);
                    in_queue[neighbor] = 1;
                }
            }
        }
    }

    return distance;
}

inline void print_distances(const Distances& distance, int start)
{
    std::cout << "\nShortest distances from vertex " << start + 1 << ":\n";

    std::cout << std::setw(10) << "Vertex"
              << std::setw(12) << "Distance" << '\n';

    for (std::size_t i = 0; i < distance.size(); ++i) {
        std::cout << std::setw(10) << i + 1
                  << std::setw(12) << distance[i] << '\n';
    }

    std::cout << "-1 means unreachable.\n";
}

inline DistanceMatrix all_distances(const Matrix& matrix)
{
    int n = static_cast<int>(matrix.size());
    DistanceMatrix result(n);

    for (int start = 0; start < n; ++start) {
        result[start] = shortest_distances(matrix, start);
    }

    return result;
}

inline Distances eccentricities(const DistanceMatrix& distances)
{
    Distances result(distances.size(), 0);

    for (std::size_t i = 0; i < distances.size(); ++i) {
        for (Distance distance : distances[i]) {
            if (distance == -1) {
                result[i] = INF;
                break;
            }

            result[i] = std::max(result[i], distance);
        }
    }

    return result;
}

inline std::string format_metric(Distance value)
{
    return value == INF ? "INF" : std::to_string(value);
}

inline void print_vertices_by_eccentricity(const char* title,
                                          const Distances& eccentricity,
                                          Distance value)
{
    std::cout << title << ':';

    for (std::size_t i = 0; i < eccentricity.size(); ++i) {
        if (eccentricity[i] == value) {
            std::cout << ' ' << i + 1;
        }
    }

    std::cout << '\n';
}

inline void print_characteristics(const DistanceMatrix& distances)
{
    print_matrix("Distance matrix", distances);
    std::cout << "-1 means unreachable.\n";

    Distances eccentricity = eccentricities(distances);

    Distance radius = *std::min_element(eccentricity.begin(),
                                        eccentricity.end());

    Distance diameter = *std::max_element(eccentricity.begin(),
                                          eccentricity.end());

    std::cout << "\nEccentricities:\n";

    std::cout << std::setw(10) << "Vertex"
              << std::setw(15) << "Eccentricity" << '\n';

    for (std::size_t i = 0; i < eccentricity.size(); ++i) {
        std::cout << std::setw(10) << i + 1
                  << std::setw(15) << format_metric(eccentricity[i]) << '\n';
    }

    std::cout << "\nRadius: " << format_metric(radius) << '\n';
    std::cout << "Diameter: " << format_metric(diameter) << '\n';

    print_vertices_by_eccentricity("Central vertices", eccentricity, radius);

    print_vertices_by_eccentricity("Peripheral vertices", eccentricity, diameter);

    if (diameter == INF) {
        std::cout << "Some vertex pairs are unreachable. INF means infinity.\n";
    }
}

#endif