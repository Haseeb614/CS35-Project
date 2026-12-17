#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

// Generates synthetic citation datasets:
//   data/gen_<N>_records.csv
//   data/gen_<N>_edges.csv
// Zero STL containers used.

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: gen_data <N>" << std::endl;
    return 1;
  }

  int n = std::atoi(argv[1]);
  if (n <= 0) {
    std::cerr << "Error: N must be a positive integer." << std::endl;
    return 1;
  }

  std::string recPath = "data/gen_" + std::to_string(n) + "_records.csv";
  std::string edgePath = "data/gen_" + std::to_string(n) + "_edges.csv";

  std::ofstream recOut(recPath.c_str());
  if (!recOut.is_open()) {
    std::cerr << "Error: cannot write " << recPath << std::endl;
    return 1;
  }

  recOut << "id,title,year,citations\n";
  for (int i = 1; i <= n; i++) {
    int year = 2000 + (i % 25);
    int citations = (i * 37) % 1000;
    recOut << i << ",Synthetic Paper " << i << "," << year << "," << citations
           << "\n";
  }
  recOut.close();

  std::ofstream edgeOut(edgePath.c_str());
  if (!edgeOut.is_open()) {
    std::cerr << "Error: cannot write " << edgePath << std::endl;
    return 1;
  }

  edgeOut << "source_id,target_id,weight\n";
  for (int i = 2; i <= n; i++) {
    int tgt1 = (i > 1) ? ((i * 7) % (i - 1)) + 1 : 1;
    int w1 = 1 + (i % 10);
    edgeOut << i << "," << tgt1 << "," << w1 << "\n";

    if (i > 3) {
      int tgt2 = 1 + ((i * 13) % (i - 1));
      if (tgt2 != tgt1) {
        int w2 = 1 + ((i * 3) % 10);
        edgeOut << i << "," << tgt2 << "," << w2 << "\n";
      }
    }
  }
  edgeOut.close();

  std::cout << "Generated " << recPath << " (" << n << " records) and "
            << edgePath << std::endl;
  return 0;
}
