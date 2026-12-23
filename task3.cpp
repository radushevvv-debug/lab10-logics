#include "graph.hpp"

bool read_arguments(int argc, char* argv[], int& n, double& probability,
                    int& start, bool& weighted, bool& directed)
{
    if (argc != 11) {
        return false;
    }

    n = 0;
    probability = -1.0;
    start = 0;

    int weighted_flag = -1;
    int directed_flag = -1;

    for (int i = 1; i < argc; i += 2) {
        std::string argument = argv[i];
        std::string value = argv[i + 1];

        if (argument == "--vertices" && n == 0) {
            if (!parse_number(value, n) || n <= 0) {
                return false;
            }
        } else if (argument == "--probability" && probability < 0.0) {
            if (!parse_number(value, probability) ||
                !(probability >= 0.0 && probability <= 100.0)) {
                return false;
            }
        } else if (argument == "--start" && start == 0) {
            if (!parse_number(value, start) || start <= 0) {
                return false;
            }
        } else if (argument == "--weighted" && weighted_flag == -1) {
            if (value != "0" && value != "1") {
                return false;
            }

            weighted_flag = (value == "1");
        } else if (argument == "--directed" && directed_flag == -1) {
            if (value != "0" && value != "1") {
                return false;
            }

            directed_flag = (value == "1");
        } else {
            return false;
        }
    }

    if (n <= 0 || probability < 0.0 ||
        start < 1 || start > n ||
        weighted_flag == -1 || directed_flag == -1) {
        return false;
    }

    weighted = (weighted_flag == 1);
    directed = (directed_flag == 1);

    --start;
    return true;
}

int main(int argc, char* argv[])
{
    int n;
    double probability;
    int start;
    bool weighted;
    bool directed;

    if (!read_arguments(argc, argv, n, probability, start,
                        weighted, directed)) {
        std::cerr << "Usage: " << argv[0]
                  << " --vertices N --probability P --start S"
                  << " --weighted 0|1 --directed 0|1\n";
        return 1;
    }

    auto rng = create_rng();

    Matrix matrix = generate_graph(n, probability, weighted, directed, rng);

    print_graph(matrix, weighted, directed);

    std::vector<int> isolated = find_isolated_vertices(matrix);

    if (!isolated.empty()) {
        std::cout << "\nIsolated vertices:";

        for (int vertex : isolated) {
            std::cout << ' ' << vertex + 1;
        }

        std::cout << "\nGraph analysis skipped.\n";
        return 0;
    }

    DistanceMatrix distances = all_distances(matrix);

    print_distances(distances[start], start);
    print_characteristics(distances);

    return 0;
}