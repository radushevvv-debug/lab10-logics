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

template <typename T>
inline bool parse_number(const std::string& text, T& value)
{
    std::istringstream input(text);

    if (!(input >> value)) {
        return false;
    }

    input >> std::ws;
    return input.eof();
}

template <typename T>
inline bool read_number(const std::string& message, T& value)
{
    std::string input;
    std::cout << message;

    return std::getline(std::cin, input) &&
           parse_number(input, value);
}

inline bool read_parameters(int& n, double& probability)
{
    if (!read_number("Enter the number of vertices: ", n) || n <= 0) {
        std::cerr << "Invalid number of vertices.\n";
        return false;
    }

    if (!read_number("Enter edge probability (0-100%): ", probability) ||
        !(probability >= 0.0 && probability <= 100.0)) {
        std::cerr << "Invalid edge probability.\n";
        return false;
    }

    return true;
}

inline std::mt19937 create_rng()
{
    std::uint64_t timestamp = static_cast<std::uint64_t>(
        std::chrono::system_clock::now().time_since_epoch().count());

    std::seed_seq seed{
        static_cast<std::uint32_t>(timestamp),
        static_cast<std::uint32_t>(timestamp >> 32)
    };

    return std::mt19937(seed);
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

template <typename T>
inline void print_matrix(const std::vector<std::vector<T>>& matrix,
                         const std::string& title)
{
    std::cout << '\n' << title << '\n';
    std::cout << std::setw(6) << "";

    for (std::size_t j = 0; j < matrix.size(); ++j) {
        std::cout << std::setw(6) << j + 1;
    }
    std::cout << '\n';

    for (std::size_t i = 0; i < matrix.size(); ++i) {
        std::cout << std::setw(6) << i + 1;

        for (T value : matrix[i]) {
            std::cout << std::setw(6) << value;
        }

        std::cout << '\n';
    }
}

inline void print_graph(const Matrix& matrix, bool weighted, bool directed)
{
    std::cout << '\n'
              << (weighted ? "Weighted" : "Unweighted")
              << ' '
              << (directed ? "directed" : "undirected")
              << " graph\n";

    print_matrix(matrix, "Adjacency matrix:");
}

inline bool read_start(int n, int& start)
{
    if (!read_number("Enter the starting vertex: ", start) ||
        start < 1 || start > n) {
        std::cerr << "Invalid starting vertex.\n";
        return false;
    }

    --start;
    return true;
}

inline std::vector<int> find_isolated_vertices(const Matrix& matrix)
{
    int n = static_cast<int>(matrix.size());
    std::vector<int> isolated_vertices;

    for (int i = 0; i < n; ++i) {
        bool isolated = true;

        for (int j = 0; j < n; ++j) {
            if (matrix[i][j] > 0 || matrix[j][i] > 0) {
                isolated = false;
                break;
            }
        }

        if (isolated) {
            isolated_vertices.push_back(i);
        }
    }

    return isolated_vertices;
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

inline void print_distances(const Distances& distance, int start = -1)
{
    std::cout << "\nDistances";

    if (start >= 0) {
        std::cout << " from vertex " << start + 1;
    }

    std::cout << ":\n";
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
    DistanceMatrix distances(n);

    for (int start = 0; start < n; ++start) {
        distances[start] = shortest_distances(matrix, start);
    }

    return distances;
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

inline void print_vertices_by_eccentricity(const Distances& eccentricity,
                                            Distance expected,
                                            const std::string& title)
{
    std::cout << title << ':';

    for (std::size_t i = 0; i < eccentricity.size(); ++i) {
        if (eccentricity[i] == expected) {
            std::cout << ' ' << i + 1;
        }
    }

    std::cout << '\n';
}

inline void print_characteristics(const DistanceMatrix& distances)
{
    print_matrix(distances, "Distance matrix:");

    Distances eccentricity = eccentricities(distances);
    Distance radius = *std::min_element(eccentricity.begin(),
                                        eccentricity.end());
    Distance diameter = *std::max_element(eccentricity.begin(),
                                          eccentricity.end());

    std::cout << "\nVertex eccentricities:\n";

    for (std::size_t i = 0; i < eccentricity.size(); ++i) {
        std::cout << "Vertex " << i + 1 << ": "
                  << format_metric(eccentricity[i]) << '\n';
    }

    std::cout << "\nRadius: " << format_metric(radius) << '\n';
    std::cout << "Diameter: " << format_metric(diameter) << '\n';

    print_vertices_by_eccentricity(eccentricity, radius,
                                    "Central vertices");
    print_vertices_by_eccentricity(eccentricity, diameter,
                                    "Peripheral vertices");

    if (diameter == INF) {
        std::cout << "Some vertex pairs are unreachable. INF means infinity.\n";
    }
}

#endif