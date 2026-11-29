#include "doctest.h"
#include "test_utils.h"

using namespace std;

TEST_SUITE_BEGIN("TASK_2");

TEST_CASE("task2_test_001")
{
    // Do thi co huong 5 tram, mode 3D Manhattan
    double weightMatrix[100][100] = {
        {0, 3, 7, 0, 0}, // 0
        {0, 0, 2, 6, 0}, // 1
        {0, 0, 0, 0, 5}, // 2
        {0, 0, 0, 0, 2}, // 3
        {0, 0, 0, 0, 0} // 4
    };
    int coords[100][3] = {{0, 0, 0}, {2, 3, 30}, {5, 1, 0}, {4, 6, 80}, {7, 5, 10}};

    int start = 0;
    int goal = 4;
    int mode = 1; // 3D Manhattan

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0,0) | f: 22 | g: 0 | h: 22\n"
          "Node: (5,1,0) | f: 23 | g: 7 | h: 16\n"
          "Node: (7,5,10) | f: 12.5 | g: 12.5 | h: 0\n");

    freePath(path);
}

TEST_CASE("task2_test_002")
{
    // Do thi co huong 5 tram, mode 3D Euclidean
    double weightMatrix[100][100] = {
        {0, 3, 7, 0, 0}, // 0
        {0, 0, 2, 6, 0}, // 1
        {0, 0, 0, 0, 5}, // 2
        {0, 0, 0, 0, 2}, // 3
        {0, 0, 0, 0, 0} // 4
    };
    int coords[100][3] = {{0, 0, 0}, {2, 3, 30}, {5, 1, 0}, {4, 6, 80}, {7, 5, 10}};

    int start = 0;
    int goal = 4;
    int mode = 2; // 3D Euclidean

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0,0) | f: 13.1909 | g: 0 | h: 13.1909\n"
          "Node: (5,1,0) | f: 17.9545 | g: 7 | h: 10.9545\n"
          "Node: (7,5,10) | f: 12.5 | g: 12.5 | h: 0\n");

    freePath(path);
}

TEST_CASE("task2_test_003")
{
    // Do thi co huong 5 tram, mode 3D Chebyshev
    double weightMatrix[100][100] = {
        {0, 3, 7, 0, 0}, // 0
        {0, 0, 2, 6, 0}, // 1
        {0, 0, 0, 0, 5}, // 2
        {0, 0, 0, 0, 2}, // 3
        {0, 0, 0, 0, 0} // 4
    };
    int coords[100][3] = {{0, 0, 0}, {2, 3, 30}, {5, 1, 0}, {4, 6, 80}, {7, 5, 10}};

    int start = 0;
    int goal = 4;
    int mode = 3; // 3D Chebyshev

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0,0) | f: 10 | g: 0 | h: 10\n"
          "Node: (5,1,0) | f: 17 | g: 7 | h: 10\n"
          "Node: (7,5,10) | f: 12.5 | g: 12.5 | h: 0\n");

    freePath(path);
}

TEST_CASE("task2_test_004")
{
    // Tram 1 rat sau (z=250) -> penalty do sau, mode 3D Manhattan
    double weightMatrix[100][100] = {
        {0, 9, 10, 0, 0, 0}, // 0
        {9, 0, 0, 0, 0, 9}, // 1
        {10, 0, 0, 8, 6, 0}, // 2
        {0, 0, 8, 0, 0, 7}, // 3
        {0, 0, 6, 0, 0, 11}, // 4
        {0, 9, 0, 7, 11, 0} // 5
    };
    int coords[100][3] = {{0, 0, 5}, {9, 2, 250}, {4, 9, 15}, {11, 8, 40}, {8, 14, 10}, {15, 12, 25}};

    int start = 0;
    int goal = 5;
    int mode = 1; // 3D Manhattan

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0,5) | f: 47 | g: 0 | h: 47\n"
          "Node: (4,9,15) | f: 35 | g: 11 | h: 24\n"
          "Node: (8,14,10) | f: 41.3 | g: 17.3 | h: 24\n"
          "Node: (15,12,25) | f: 29.95 | g: 29.95 | h: 0\n");

    freePath(path);
}

TEST_CASE("task2_test_005")
{
    // Tram 1 rat sau (z=250) -> penalty do sau, mode 3D Euclidean
    double weightMatrix[100][100] = {
        {0, 9, 10, 0, 0, 0}, // 0
        {9, 0, 0, 0, 0, 9}, // 1
        {10, 0, 0, 8, 6, 0}, // 2
        {0, 0, 8, 0, 0, 7}, // 3
        {0, 0, 6, 0, 0, 11}, // 4
        {0, 9, 0, 7, 11, 0} // 5
    };
    int coords[100][3] = {{0, 0, 5}, {9, 2, 250}, {4, 9, 15}, {11, 8, 40}, {8, 14, 10}, {15, 12, 25}};

    int start = 0;
    int goal = 5;
    int mode = 2; // 3D Euclidean

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0,5) | f: 27.7308 | g: 0 | h: 27.7308\n"
          "Node: (4,9,15) | f: 26.1658 | g: 11 | h: 15.1658\n"
          "Node: (8,14,10) | f: 33.9733 | g: 17.3 | h: 16.6733\n"
          "Node: (15,12,25) | f: 29.95 | g: 29.95 | h: 0\n");

    freePath(path);
}

TEST_CASE("task2_test_006")
{
    // Tram 1 rat sau (z=250) -> penalty do sau, mode 3D Chebyshev
    double weightMatrix[100][100] = {
        {0, 9, 10, 0, 0, 0}, // 0
        {9, 0, 0, 0, 0, 9}, // 1
        {10, 0, 0, 8, 6, 0}, // 2
        {0, 0, 8, 0, 0, 7}, // 3
        {0, 0, 6, 0, 0, 11}, // 4
        {0, 9, 0, 7, 11, 0} // 5
    };
    int coords[100][3] = {{0, 0, 5}, {9, 2, 250}, {4, 9, 15}, {11, 8, 40}, {8, 14, 10}, {15, 12, 25}};

    int start = 0;
    int goal = 5;
    int mode = 3; // 3D Chebyshev

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0,5) | f: 20 | g: 0 | h: 20\n"
          "Node: (4,9,15) | f: 22 | g: 11 | h: 11\n"
          "Node: (8,14,10) | f: 32.3 | g: 17.3 | h: 15\n"
          "Node: (15,12,25) | f: 29.95 | g: 29.95 | h: 0\n");

    freePath(path);
}

TEST_CASE("task2_test_007")
{
    // Khong co duong di -> nullptr
    double weightMatrix[100][100] = {
        {0, 0, 4, 0}, // 0
        {0, 0, 0, 6}, // 1
        {4, 0, 0, 0}, // 2
        {0, 6, 0, 0} // 3
    };
    int coords[100][3] = {{0, 0, 0}, {4, 3, 0}, {8, 6, 0}, {12, 9, 0}};

    int start = 0;
    int goal = 3;
    int mode = 2; // 3D Euclidean

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(path == nullptr);
    CHECK(buffer.str() ==
          "Solution Path:\n");

    freePath(path);
}

TEST_CASE("task2_test_008")
{
    // start == goal
    double weightMatrix[100][100] = {
        {0, 4, 0}, // 0
        {4, 0, 4}, // 1
        {0, 4, 0} // 2
    };
    int coords[100][3] = {{1, 1, 5}, {4, 5, 5}, {7, 9, 5}};

    int start = 0;
    int goal = 0;
    int mode = 1; // 3D Manhattan

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (1,1,5) | f: 0 | g: 0 | h: 0\n");

    freePath(path);
}

TEST_CASE("task2_test_009")
{
    // task2/edges1.txt + coords1.txt, mode 3D Manhattan
    double weightMatrix[100][100] = {0};
    int coords[100][3] = {{0}};
    loadUndirectedEdges("tests/input/task2/edges1.txt", weightMatrix);
    loadCoords3D("tests/input/task2/coords1.txt", coords);

    int start = 57;
    int goal = 46;
    int mode = 1;

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (79,67,250) | f: 229 | g: 0 | h: 229\n"
        "Node: (81,74,113) | f: 108.093 | g: 21.093 | h: 87\n"
        "Node: (77,82,180) | f: 184.465 | g: 40.465 | h: 144\n"
        "Node: (68,81,44) | f: 103.021 | g: 69.021 | h: 34\n"
        "Node: (59,75,217) | f: 276.879 | g: 108.879 | h: 168\n"
        "Node: (57,77,190) | f: 249.689 | g: 112.689 | h: 137\n"
        "Node: (52,81,62) | f: 129.333 | g: 129.333 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task2_test_010")
{
    // task2/edges1.txt + coords1.txt, mode 3D Euclidean
    double weightMatrix[100][100] = {0};
    int coords[100][3] = {{0}};
    loadUndirectedEdges("tests/input/task2/edges1.txt", weightMatrix);
    loadCoords3D("tests/input/task2/coords1.txt", coords);

    int start = 12;
    int goal = 48;
    int mode = 2;

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (6,98,256) | f: 56.0089 | g: 0 | h: 56.0089\n"
        "Node: (20,100,87) | f: 193.219 | g: 43.847 | h: 149.372\n"
        "Node: (30,95,202) | f: 109.154 | g: 68.142 | h: 41.0122\n"
        "Node: (32,95,194) | f: 117.145 | g: 70.95 | h: 46.1952\n"
        "Node: (38,89,238) | f: 107.523 | g: 87.078 | h: 20.445\n"
        "Node: (37,81,104) | f: 234.121 | g: 106.266 | h: 127.855\n"
        "Node: (42,76,231) | f: 134.261 | g: 126.015 | h: 8.24621\n"
        "Node: (50,74,231) | f: 136.515 | g: 136.515 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task2_test_011")
{
    // task2/edges1.txt + coords1.txt, mode 3D Chebyshev
    double weightMatrix[100][100] = {0};
    int coords[100][3] = {{0}};
    loadUndirectedEdges("tests/input/task2/edges1.txt", weightMatrix);
    loadCoords3D("tests/input/task2/coords1.txt", coords);

    int start = 24;
    int goal = 55;
    int mode = 3;

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (40,7,143) | f: 59 | g: 0 | h: 59\n"
        "Node: (38,11,90) | f: 69.038 | g: 7.038 | h: 62\n"
        "Node: (39,18,0) | f: 175.188 | g: 23.188 | h: 152\n"
        "Node: (40,30,153) | f: 100.174 | g: 64.174 | h: 36\n"
        "Node: (28,33,94) | f: 146.66 | g: 88.66 | h: 58\n"
        "Node: (15,44,129) | f: 140.955 | g: 117.955 | h: 23\n"
        "Node: (18,52,245) | f: 235.147 | g: 142.147 | h: 93\n"
        "Node: (15,65,79) | f: 256.377 | g: 183.377 | h: 73\n"
        "Node: (17,66,152) | f: 187.529 | g: 187.529 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task2_test_012")
{
    // task2/edges2.txt + coords2.txt, mode 3D Manhattan
    double weightMatrix[100][100] = {0};
    int coords[100][3] = {{0}};
    loadUndirectedEdges("tests/input/task2/edges2.txt", weightMatrix);
    loadCoords3D("tests/input/task2/coords2.txt", coords);

    int start = 94;
    int goal = 78;
    int mode = 1;

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (79,39,115) | f: 146 | g: 0 | h: 146\n"
        "Node: (82,54,131) | f: 137.808 | g: 21.808 | h: 116\n"
        "Node: (76,60,153) | f: 123.032 | g: 33.032 | h: 90\n"
        "Node: (68,68,244) | f: 126.109 | g: 61.109 | h: 65\n"
        "Node: (71,78,245) | f: 125.724 | g: 72.724 | h: 53\n"
        "Node: (74,81,163) | f: 143.916 | g: 82.916 | h: 61\n"
        "Node: (80,88,211) | f: 100.084 | g: 100.084 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task2_test_013")
{
    // task2/edges2.txt + coords2.txt, mode 3D Euclidean
    double weightMatrix[100][100] = {0};
    int coords[100][3] = {{0}};
    loadUndirectedEdges("tests/input/task2/edges2.txt", weightMatrix);
    loadCoords3D("tests/input/task2/coords2.txt", coords);

    int start = 9;
    int goal = 90;
    int mode = 2;

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (52,25,142) | f: 24.1868 | g: 0 | h: 24.1868\n"
        "Node: (47,23,135) | f: 28.8565 | g: 7.062 | h: 21.7945\n"
        "Node: (42,30,169) | f: 71.223 | g: 21.534 | h: 49.689\n"
        "Node: (44,32,102) | f: 50.2932 | g: 26.21 | h: 24.0832\n"
        "Node: (56,38,122) | f: 45.77 | g: 45.77 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task2_test_014")
{
    // task2/edges2.txt + coords2.txt, mode 3D Chebyshev
    double weightMatrix[100][100] = {0};
    int coords[100][3] = {{0}};
    loadUndirectedEdges("tests/input/task2/edges2.txt", weightMatrix);
    loadCoords3D("tests/input/task2/coords2.txt", coords);

    int start = 37;
    int goal = 65;
    int mode = 3;

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (57,77,293) | f: 170 | g: 0 | h: 170\n"
        "Node: (63,83,264) | f: 155.19 | g: 14.19 | h: 141\n"
        "Node: (66,87,76) | f: 79.046 | g: 32.046 | h: 47\n"
        "Node: (69,96,123) | f: 50.715 | g: 50.715 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task2_test_015")
{
    // task2/edges3.txt + coords3.txt, mode 3D Manhattan
    double weightMatrix[100][100] = {0};
    int coords[100][3] = {{0}};
    loadUndirectedEdges("tests/input/task2/edges3.txt", weightMatrix);
    loadCoords3D("tests/input/task2/coords3.txt", coords);

    int start = 61;
    int goal = 22;
    int mode = 1;

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (98,66,125) | f: 86 | g: 0 | h: 86\n"
        "Node: (97,77,105) | f: 111.88 | g: 17.88 | h: 94\n"
        "Node: (100,80,37) | f: 189.288 | g: 27.288 | h: 162\n"
        "Node: (94,86,187) | f: 49.038 | g: 49.038 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task2_test_016")
{
    // task2/edges3.txt + coords3.txt, mode 3D Euclidean
    double weightMatrix[100][100] = {0};
    int coords[100][3] = {{0}};
    loadUndirectedEdges("tests/input/task2/edges3.txt", weightMatrix);
    loadCoords3D("tests/input/task2/coords3.txt", coords);

    int start = 30;
    int goal = 51;
    int mode = 2;

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (55,96,71) | f: 18.7083 | g: 0 | h: 18.7083\n"
        "Node: (63,87,129) | f: 70.5124 | g: 19.434 | h: 51.0784\n"
        "Node: (57,81,25) | f: 97.1432 | g: 40.038 | h: 57.1052\n"
        "Node: (53,77,64) | f: 69.6631 | g: 50.324 | h: 19.3391\n"
        "Node: (46,83,81) | f: 62.375 | g: 62.375 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task2_test_017")
{
    // task2/edges3.txt + coords3.txt, mode 3D Chebyshev
    double weightMatrix[100][100] = {0};
    int coords[100][3] = {{0}};
    loadUndirectedEdges("tests/input/task2/edges3.txt", weightMatrix);
    loadCoords3D("tests/input/task2/coords3.txt", coords);

    int start = 33;
    int goal = 71;
    int mode = 3;

    PathNode *path = findAUVPath(weightMatrix, coords, start, goal, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (40,51,26) | f: 165 | g: 0 | h: 165\n"
        "Node: (30,46,267) | f: 121.012 | g: 45.012 | h: 76\n"
        "Node: (25,43,284) | f: 145.734 | g: 52.734 | h: 93\n"
        "Node: (17,45,230) | f: 108.058 | g: 69.058 | h: 39\n"
        "Node: (17,51,168) | f: 104.694 | g: 81.694 | h: 23\n"
        "Node: (3,49,181) | f: 118.853 | g: 97.853 | h: 21\n"
        "Node: (1,34,124) | f: 190.915 | g: 123.915 | h: 67\n"
        "Node: (13,28,191) | f: 152.472 | g: 152.472 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_SUITE_END();
