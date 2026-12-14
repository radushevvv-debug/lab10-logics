#include "graph.hpp"

#include <exception>

bool read_arguments(int argc, char* argv[], bool& weighted, bool& directed)
{
    if (argc != 5) {
        return false;
    }

    int weighted_value = -1;
    int directed_value = -1;

    for (int i = 1; i < argc; i += 2) {
        std::string name = argv[i];
        std::string value = argv[i + 1];

        if (value != "0" && value != "1") {
            return false;
        }

        int flag = value == "1" ? 1 : 0;

        if (name == "--weighted" && weighted_value == -1) {
            weighted_value = flag;
        } else if (name == "--directed" && directed_value == -1) {
            directed_value = flag;
        } else {
            return false;
        }
    }

    weighted = weighted_value == 1;
    directed = directed_value == 1;

    return true;
}

int main(int argc, char* argv[])
{
    bool weighted;
    bool directed;

    if (!read_arguments(argc, argv, weighted, directed)) {
        std::cerr << "Usage: " << argv[0]
                  << " --weighted 0|1 --directed 0|1\n";
        return 1;
    }

    try {
        int n;
        double probability;

        if (!read_parameters(n, probability)) {
            return 1;
        }

        auto rng = create_rng();

        Matrix matrix = generate_graph(n, probability, weighted, directed, rng);
        print_graph(matrix, weighted, directed);

        int start;

        if (!read_start(n, start)) {
            return 1;
        }

        DistanceMatrix distances = all_distances(matrix);

        print_distances(distances[start], start);
        print_characteristics(distances);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}