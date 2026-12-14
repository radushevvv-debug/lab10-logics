#include "graph.hpp"

#include <exception>

int main()
{
    try {
        int n;
        double probability;

        if (!read_parameters(n, probability)) {
            return 1;
        }

        auto rng = create_rng();

        for (bool directed : {false, true}) {
            Matrix matrix = generate_graph(n, probability, true, directed, rng);
            print_graph(matrix, true, directed);

            int start;

            if (!read_start(n, start)) {
                return 1;
            }

            Distances distance = shortest_distances(matrix, start);
            print_distances(distance, start);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}