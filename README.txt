Smart Campus Navigation and Facility Analytics System

C++ campus facility, graph and department project. The graph features include
building and neighbor display, degree statistics, BFS reachability, shortest
paths and a connectivity report. Department features are described below.
Facility name/category search, the category report and custom hash-table ID
lookup still need to be completed by the facility module owner.

Build from the project root with CMake and a C++11-compatible compiler:
  cmake -S . -B build
  cmake --build build
Run the resulting SmartCampusNavigation executable from the project root:
  ./build/SmartCampusNavigation
  ./build/SmartCampusNavigation testdata/graph-validation
Executable location may differ by generator (e.g. build/Debug on Windows).
The existing Windows VS Code launch configuration uses build/ninja; build it:
  cmake --build build/ninja

The optional first argument selects the data directory; the default is data/.
Paths are relative to the working directory, so run from the project root.
Final graph menu options:
  5  View campus graph
  6  Display graph counts and degrees
  7  Find reachable buildings (BFS)
  8  Find shortest path (BFS)
  17 Graph connectivity report
  0  Exit
Building names can contain spaces. Matching ignores capitalization and spaces
at the beginning or end. Shortest paths show one building per line and the
number of connections. When routes tie, neighbor insertion order decides which
one is shown. The connectivity report lists totals, all highest-degree ties,
isolated buildings and the number of connected components.

Layout:
  src/ and include/ : C++ implementations and headers
  data/            : unchanged instructor starter data
  testdata/        : separate graph validation, empty and route-tie test data
  test_results.txt : actual graph/menu test output 
  design_document.txt : current graph/BFS design notes

Manual graph tests:
  1. Run with the default data directory. Choose 5 to inspect the graph,
     then 6 to check counts and degrees (7 buildings and 6 connections).
  2. Choose 7 and enter Library; repeat with Observatory and an unknown name.
     Library reaches 6 of 7 buildings; Observatory reaches only itself.
  3. Try blank input, letters and an out-of-range menu number, then choose 6
     to confirm the menu still works after an error.
  4. Choose 8 and enter Library, then Gym. The route should go through Student
     Union and use 2 connections. Also try the same building twice, an unknown
     endpoint and Library to Observatory (no path).
  5. Choose 17. Student Union has the highest degree (3), Observatory is isolated,
     and the sample graph has 2 connected components.
  6. Run with testdata/graph-validation and repeat options 5, 6, 7 and 17.
     Try Island and Alpha Hall as BFS starts and check the rejected records.
  7. Run with testdata/graph-routes. Choose 8 with Start and Finish; the route
     must go through Right, not Left. Option 17 should show four buildings tied
     at degree 2, Lone as isolated and 2 components.
  8. Run with testdata/graph-empty to check empty-graph behavior. For missing
     files, use a nonexistent directory such as testdata/graph-missing.
  9. Choose 0 to exit cleanly.
No separate test script is needed. See the B-F1 through B-F16 entries in
test_results.txt for the Final inputs, expected results and actual output.
All 16 recorded graph/menu checks passed locally on Windows. CELL verification
is still outstanding. Earlier M1 test entries use the old menu numbers.

Department tree (Member C, Rainier Velasco)
  Modules: DepartmentNode, DepartmentTree, DepartmentMenu, DepartmentUtil.
  General tree: each node keeps a vector of child pointers (any number of
  children, insertion order). The tree owns every node and frees them in
  its destructor.
  Final menu options:
    9 add department      10 search department    11 hierarchy (indented)
    12 preorder           13 postorder            14 level order (queue)
    15 department statistics (total, leaves, height; N/A when empty)
  Manual department test:
    1. Run with data/ and choose 11, 12, 13, 14 and 15
       (expected statistics: 7 departments, 4 leaves, height 2).
    2. Run with testdata/dept_empty and choose 15 (height N/A), then 9 to add
       a root (no parent prompt), then 15 again.
    3. Run with testdata/dept_rootonly and testdata/dept_deep and repeat 13-15.
  See test_results.txt (C-01 to C-36) for exact inputs and outputs.
