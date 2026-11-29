#include "doctest.h"
#include "test_utils.h"

using namespace std;

TEST_SUITE_BEGIN("TASK_3");

TEST_CASE("task3_test_001")
{
    // Ngan-rui ro (0-1-3) vs dai-an toan (0-2-3), lambda = 0
    double distMatrix[100][100] = {
        {0, 2, 3, 0}, // 0
        {2, 0, 0, 3}, // 1
        {3, 0, 0, 3}, // 2
        {0, 3, 3, 0} // 3
    };
    double riskMatrix[100][100] = {
        {0, 0.3, 0.05, 0}, // 0
        {0.3, 0, 0, 0.4}, // 1
        {0.05, 0, 0, 0.05}, // 2
        {0, 0.4, 0.05, 0} // 3
    };
    int coords[100][2] = {{0, 0}, {1, 2}, {3, -2}, {4, 0}};

    int start = 0;
    int goal = 3;
    double lambda = 0;
    int mode = 2; // Euclidean

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0) | f: 4 | g: 0 | h: 4\n"
          "Node: (1,2) | f: 5.60555 | g: 2 | h: 3.60555\n"
          "Node: (4,0) | f: 5 | g: 5 | h: 0\n");
    const double expectedPSafe[] = {1, 0.7, 0.42};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 3);

    freePath(path);
}

TEST_CASE("task3_test_002")
{
    // Ngan-rui ro (0-1-3) vs dai-an toan (0-2-3), lambda = 1
    double distMatrix[100][100] = {
        {0, 2, 3, 0}, // 0
        {2, 0, 0, 3}, // 1
        {3, 0, 0, 3}, // 2
        {0, 3, 3, 0} // 3
    };
    double riskMatrix[100][100] = {
        {0, 0.3, 0.05, 0}, // 0
        {0.3, 0, 0, 0.4}, // 1
        {0.05, 0, 0, 0.05}, // 2
        {0, 0.4, 0.05, 0} // 3
    };
    int coords[100][2] = {{0, 0}, {1, 2}, {3, -2}, {4, 0}};

    int start = 0;
    int goal = 3;
    double lambda = 1;
    int mode = 2; // Euclidean

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0) | f: 4 | g: 0 | h: 4\n"
          "Node: (1,2) | f: 5.90555 | g: 2.3 | h: 3.60555\n"
          "Node: (4,0) | f: 5.7 | g: 5.7 | h: 0\n");
    const double expectedPSafe[] = {1, 0.7, 0.42};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 3);

    freePath(path);
}

TEST_CASE("task3_test_003")
{
    // Ngan-rui ro (0-1-3) vs dai-an toan (0-2-3), lambda = 4
    double distMatrix[100][100] = {
        {0, 2, 3, 0}, // 0
        {2, 0, 0, 3}, // 1
        {3, 0, 0, 3}, // 2
        {0, 3, 3, 0} // 3
    };
    double riskMatrix[100][100] = {
        {0, 0.3, 0.05, 0}, // 0
        {0.3, 0, 0, 0.4}, // 1
        {0.05, 0, 0, 0.05}, // 2
        {0, 0.4, 0.05, 0} // 3
    };
    int coords[100][2] = {{0, 0}, {1, 2}, {3, -2}, {4, 0}};

    int start = 0;
    int goal = 3;
    double lambda = 4;
    int mode = 2; // Euclidean

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0) | f: 4 | g: 0 | h: 4\n"
          "Node: (3,-2) | f: 5.43607 | g: 3.2 | h: 2.23607\n"
          "Node: (4,0) | f: 6.4 | g: 6.4 | h: 0\n");
    const double expectedPSafe[] = {1, 0.95, 0.9025};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 3);

    freePath(path);
}

TEST_CASE("task3_test_004")
{
    // Ngan-rui ro (0-1-3) vs dai-an toan (0-2-3), lambda = 8
    double distMatrix[100][100] = {
        {0, 2, 3, 0}, // 0
        {2, 0, 0, 3}, // 1
        {3, 0, 0, 3}, // 2
        {0, 3, 3, 0} // 3
    };
    double riskMatrix[100][100] = {
        {0, 0.3, 0.05, 0}, // 0
        {0.3, 0, 0, 0.4}, // 1
        {0.05, 0, 0, 0.05}, // 2
        {0, 0.4, 0.05, 0} // 3
    };
    int coords[100][2] = {{0, 0}, {1, 2}, {3, -2}, {4, 0}};

    int start = 0;
    int goal = 3;
    double lambda = 8;
    int mode = 2; // Euclidean

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0) | f: 4 | g: 0 | h: 4\n"
          "Node: (3,-2) | f: 5.63607 | g: 3.4 | h: 2.23607\n"
          "Node: (4,0) | f: 6.8 | g: 6.8 | h: 0\n");
    const double expectedPSafe[] = {1, 0.95, 0.9025};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 3);

    freePath(path);
}

TEST_CASE("task3_test_005")
{
    // Nhu tren, lambda = 4, Manhattan
    double distMatrix[100][100] = {
        {0, 2, 3, 0}, // 0
        {2, 0, 0, 3}, // 1
        {3, 0, 0, 3}, // 2
        {0, 3, 3, 0} // 3
    };
    double riskMatrix[100][100] = {
        {0, 0.3, 0.05, 0}, // 0
        {0.3, 0, 0, 0.4}, // 1
        {0.05, 0, 0, 0.05}, // 2
        {0, 0.4, 0.05, 0} // 3
    };
    int coords[100][2] = {{0, 0}, {1, 2}, {3, -2}, {4, 0}};

    int start = 0;
    int goal = 3;
    double lambda = 4;
    int mode = 1; // Manhattan

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0) | f: 4 | g: 0 | h: 4\n"
          "Node: (3,-2) | f: 6.2 | g: 3.2 | h: 3\n"
          "Node: (4,0) | f: 6.4 | g: 6.4 | h: 0\n");
    const double expectedPSafe[] = {1, 0.95, 0.9025};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 3);

    freePath(path);
}

TEST_CASE("task3_test_006")
{
    // Do thi co huong, canh tat 0->2 rui ro 0.85, lambda = 1
    double distMatrix[100][100] = {
        {0, 1.5, 2, 0, 0}, // 0
        {0, 0, 1.5, 0, 0}, // 1
        {0, 0, 0, 1.5, 0}, // 2
        {0, 0, 0, 0, 1.5}, // 3
        {0, 0, 0, 0, 0} // 4
    };
    double riskMatrix[100][100] = {
        {0, 0.05, 0.85, 0, 0}, // 0
        {0, 0, 0.05, 0, 0}, // 1
        {0, 0, 0, 0.05, 0}, // 2
        {0, 0, 0, 0, 0.05}, // 3
        {0, 0, 0, 0, 0} // 4
    };
    int coords[100][2] = {{0, 0}, {1, 1}, {2, 0}, {3, 1}, {4, 0}};

    int start = 0;
    int goal = 4;
    double lambda = 1;
    int mode = 2; // Euclidean

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0) | f: 4 | g: 0 | h: 4\n"
          "Node: (2,0) | f: 4.85 | g: 2.85 | h: 2\n"
          "Node: (3,1) | f: 5.81421 | g: 4.4 | h: 1.41421\n"
          "Node: (4,0) | f: 5.95 | g: 5.95 | h: 0\n");
    const double expectedPSafe[] = {1, 0.15, 0.1425, 0.135375};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 4);

    freePath(path);
}

TEST_CASE("task3_test_007")
{
    // Do thi co huong, lambda = 0 -> chi xet khoang cach
    double distMatrix[100][100] = {
        {0, 1.5, 2, 0, 0}, // 0
        {0, 0, 1.5, 0, 0}, // 1
        {0, 0, 0, 1.5, 0}, // 2
        {0, 0, 0, 0, 1.5}, // 3
        {0, 0, 0, 0, 0} // 4
    };
    double riskMatrix[100][100] = {
        {0, 0.05, 0.85, 0, 0}, // 0
        {0, 0, 0.05, 0, 0}, // 1
        {0, 0, 0, 0.05, 0}, // 2
        {0, 0, 0, 0, 0.05}, // 3
        {0, 0, 0, 0, 0} // 4
    };
    int coords[100][2] = {{0, 0}, {1, 1}, {2, 0}, {3, 1}, {4, 0}};

    int start = 0;
    int goal = 4;
    double lambda = 0;
    int mode = 2; // Euclidean

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0,0) | f: 4 | g: 0 | h: 4\n"
          "Node: (2,0) | f: 4 | g: 2 | h: 2\n"
          "Node: (3,1) | f: 4.91421 | g: 3.5 | h: 1.41421\n"
          "Node: (4,0) | f: 5 | g: 5 | h: 0\n");
    const double expectedPSafe[] = {1, 0.15, 0.1425, 0.135375};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 4);

    freePath(path);
}

TEST_CASE("task3_test_008")
{
    // Khong co duong di -> nullptr
    double distMatrix[100][100] = {
        {0, 2, 0, 0}, // 0
        {2, 0, 0, 0}, // 1
        {0, 0, 0, 1}, // 2
        {0, 0, 1, 0} // 3
    };
    double riskMatrix[100][100] = {
        {0, 0.1, 0, 0}, // 0
        {0.1, 0, 0, 0}, // 1
        {0, 0, 0, 0.3}, // 2
        {0, 0, 0.3, 0} // 3
    };
    int coords[100][2] = {{0, 0}, {0, 2}, {2, 2}, {3, 3}};

    int start = 0;
    int goal = 3;
    double lambda = 2;
    int mode = 2; // Euclidean

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(path == nullptr);
    CHECK(buffer.str() ==
          "Solution Path:\n");

    freePath(path);
}

TEST_CASE("task3_test_009")
{
    // task3/edges1.txt + coords1.txt, lambda = 0, mode Euclidean
    double distMatrix[100][100] = {0};
    double riskMatrix[100][100] = {0};
    int coords[100][2] = {{0}};
    loadRiskEdges("tests/input/task3/edges1.txt", distMatrix, riskMatrix);
    loadCoords2D("tests/input/task3/coords1.txt", coords);

    int start = 23;
    int goal = 39;
    double lambda = 0;
    int mode = 2;

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (47,56) | f: 12.0416 | g: 0 | h: 12.0416\n"
        "Node: (52,58) | f: 12.9711 | g: 5.9 | h: 7.07107\n"
        "Node: (59,57) | f: 14.1 | g: 14.1 | h: 0\n";

    CHECK(buffer.str() == expected);
    const double expectedPSafe[] = {1, 0.9, 0.72};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 3);
    freePath(path);
}

TEST_CASE("task3_test_010")
{
    // task3/edges1.txt + coords1.txt, lambda = 10, mode Euclidean
    double distMatrix[100][100] = {0};
    double riskMatrix[100][100] = {0};
    int coords[100][2] = {{0}};
    loadRiskEdges("tests/input/task3/edges1.txt", distMatrix, riskMatrix);
    loadCoords2D("tests/input/task3/coords1.txt", coords);

    int start = 9;
    int goal = 17;
    double lambda = 10;
    int mode = 2;

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (30,24) | f: 33.3017 | g: 0 | h: 33.3017\n"
        "Node: (32,31) | f: 38.9591 | g: 11.5 | h: 27.4591\n"
        "Node: (36,32) | f: 39.6008 | g: 16 | h: 23.6008\n"
        "Node: (39,33) | f: 43.5155 | g: 22.9 | h: 20.6155\n"
        "Node: (37,40) | f: 50.4737 | g: 31.5 | h: 18.9737\n"
        "Node: (45,43) | f: 52.3403 | g: 41.9 | h: 10.4403\n"
        "Node: (52,48) | f: 56.6056 | g: 53 | h: 3.60555\n"
        "Node: (55,46) | f: 57.3 | g: 57.3 | h: 0\n";

    CHECK(buffer.str() == expected);
    const double expectedPSafe[] = {1, 0.7, 0.7, 0.49, 0.4655, 0.41895, 0.4147605, 0.4147605};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 8);
    freePath(path);
}

TEST_CASE("task3_test_011")
{
    // task3/edges1.txt + coords1.txt, lambda = 5, mode Manhattan
    double distMatrix[100][100] = {0};
    double riskMatrix[100][100] = {0};
    int coords[100][2] = {{0}};
    loadRiskEdges("tests/input/task3/edges1.txt", distMatrix, riskMatrix);
    loadCoords2D("tests/input/task3/coords1.txt", coords);

    int start = 46;
    int goal = 8;
    double lambda = 5;
    int mode = 1;

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (1,33) | f: 54 | g: 0 | h: 54\n"
        "Node: (2,33) | f: 55.7 | g: 2.7 | h: 53\n"
        "Node: (6,33) | f: 55.8 | g: 6.8 | h: 49\n"
        "Node: (7,30) | f: 56.3 | g: 11.3 | h: 45\n"
        "Node: (7,22) | f: 58.6 | g: 21.6 | h: 37\n"
        "Node: (8,14) | f: 61.4 | g: 33.4 | h: 28\n"
        "Node: (13,8) | f: 62.2 | g: 45.2 | h: 17\n"
        "Node: (20,3) | f: 61.25 | g: 56.25 | h: 5\n"
        "Node: (24,2) | f: 61.65 | g: 61.65 | h: 0\n";

    CHECK(buffer.str() == expected);
    const double expectedPSafe[] = {1, 0.7, 0.7, 0.56, 0.504, 0.3528, 0.1764, 0.16758, 0.150822};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 9);
    freePath(path);
}

TEST_CASE("task3_test_012")
{
    // task3/edges2.txt + coords2.txt, lambda = 0, mode Euclidean
    double distMatrix[100][100] = {0};
    double riskMatrix[100][100] = {0};
    int coords[100][2] = {{0}};
    loadRiskEdges("tests/input/task3/edges2.txt", distMatrix, riskMatrix);
    loadCoords2D("tests/input/task3/coords2.txt", coords);

    int start = 88;
    int goal = 38;
    double lambda = 0;
    int mode = 2;

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (58,40) | f: 35.4683 | g: 0 | h: 35.4683\n"
        "Node: (51,42) | f: 36.3312 | g: 8.1 | h: 28.2312\n"
        "Node: (44,44) | f: 37.2238 | g: 16.2 | h: 21.0238\n"
        "Node: (40,41) | f: 41.5094 | g: 22.3 | h: 19.2094\n"
        "Node: (34,44) | f: 43.6279 | g: 30.9 | h: 12.7279\n"
        "Node: (32,46) | f: 44.0995 | g: 34.2 | h: 9.89949\n"
        "Node: (26,51) | f: 45.8361 | g: 43.6 | h: 2.23607\n"
        "Node: (25,53) | f: 45.9 | g: 45.9 | h: 0\n";

    CHECK(buffer.str() == expected);
    const double expectedPSafe[] = {1, 0.99, 0.99, 0.693, 0.693, 0.693, 0.693, 0.65835};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 8);
    freePath(path);
}

TEST_CASE("task3_test_013")
{
    // task3/edges2.txt + coords2.txt, lambda = 10, mode Euclidean
    double distMatrix[100][100] = {0};
    double riskMatrix[100][100] = {0};
    int coords[100][2] = {{0}};
    loadRiskEdges("tests/input/task3/edges2.txt", distMatrix, riskMatrix);
    loadCoords2D("tests/input/task3/coords2.txt", coords);

    int start = 68;
    int goal = 15;
    double lambda = 10;
    int mode = 2;

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (7,25) | f: 21.1896 | g: 0 | h: 21.1896\n"
        "Node: (2,23) | f: 32.8951 | g: 7.4 | h: 25.4951\n"
        "Node: (4,14) | f: 42.3452 | g: 19 | h: 23.3452\n"
        "Node: (12,15) | f: 44.4971 | g: 29.2 | h: 15.2971\n"
        "Node: (16,12) | f: 51.03 | g: 38.5 | h: 12.53\n"
        "Node: (25,13) | f: 56.9852 | g: 51.6 | h: 5.38516\n"
        "Node: (26,15) | f: 57.5623 | g: 54.4 | h: 3.16228\n"
        "Node: (25,17) | f: 59.3361 | g: 57.1 | h: 2.23607\n"
        "Node: (27,18) | f: 60.5 | g: 60.5 | h: 0\n";

    CHECK(buffer.str() == expected);
    const double expectedPSafe[] = {1, 0.9, 0.72, 0.684, 0.4788, 0.33516, 0.318402, 0.318402, 0.3024819};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 9);
    freePath(path);
}

TEST_CASE("task3_test_014")
{
    // task3/edges2.txt + coords2.txt, lambda = 5, mode Manhattan
    double distMatrix[100][100] = {0};
    double riskMatrix[100][100] = {0};
    int coords[100][2] = {{0}};
    loadRiskEdges("tests/input/task3/edges2.txt", distMatrix, riskMatrix);
    loadCoords2D("tests/input/task3/coords2.txt", coords);

    int start = 26;
    int goal = 52;
    double lambda = 5;
    int mode = 1;

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (25,5) | f: 74 | g: 0 | h: 74\n"
        "Node: (20,4) | f: 75.7 | g: 5.7 | h: 70\n"
        "Node: (16,12) | f: 72.8 | g: 14.8 | h: 58\n"
        "Node: (12,15) | f: 73.6 | g: 22.6 | h: 51\n"
        "Node: (4,14) | f: 76.55 | g: 32.55 | h: 44\n"
        "Node: (2,23) | f: 78.15 | g: 43.15 | h: 35\n"
        "Node: (0,32) | f: 83.4 | g: 55.4 | h: 28\n"
        "Node: (7,38) | f: 91.8 | g: 68.8 | h: 23\n"
        "Node: (10,45) | f: 97.35 | g: 78.35 | h: 19\n"
        "Node: (3,54) | f: 92.95 | g: 89.95 | h: 3\n"
        "Node: (3,57) | f: 93.65 | g: 93.65 | h: 0\n";

    CHECK(buffer.str() == expected);
    const double expectedPSafe[] = {1, 0.9, 0.9, 0.63, 0.5985, 0.4788, 0.45486, 0.318402, 0.31521798, 0.31521798, 0.31521798};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 11);
    freePath(path);
}

TEST_CASE("task3_test_015")
{
    // task3/edges3.txt + coords3.txt, lambda = 0, mode Euclidean
    double distMatrix[100][100] = {0};
    double riskMatrix[100][100] = {0};
    int coords[100][2] = {{0}};
    loadRiskEdges("tests/input/task3/edges3.txt", distMatrix, riskMatrix);
    loadCoords2D("tests/input/task3/coords3.txt", coords);

    int start = 40;
    int goal = 48;
    double lambda = 0;
    int mode = 2;

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (40,36) | f: 14.2127 | g: 0 | h: 14.2127\n"
        "Node: (41,33) | f: 16.0062 | g: 3.2 | h: 12.8062\n"
        "Node: (33,29) | f: 18.7721 | g: 14.3 | h: 4.47214\n"
        "Node: (31,25) | f: 18.9 | g: 18.9 | h: 0\n";

    CHECK(buffer.str() == expected);
    const double expectedPSafe[] = {1, 0.8, 0.8, 0.56};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 4);
    freePath(path);
}

TEST_CASE("task3_test_016")
{
    // task3/edges3.txt + coords3.txt, lambda = 10, mode Euclidean
    double distMatrix[100][100] = {0};
    double riskMatrix[100][100] = {0};
    int coords[100][2] = {{0}};
    loadRiskEdges("tests/input/task3/edges3.txt", distMatrix, riskMatrix);
    loadCoords2D("tests/input/task3/coords3.txt", coords);

    int start = 73;
    int goal = 2;
    double lambda = 10;
    int mode = 2;

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (23,30) | f: 6.7082 | g: 0 | h: 6.7082\n"
        "Node: (27,26) | f: 15.4801 | g: 8.2 | h: 7.28011\n"
        "Node: (26,23) | f: 18.6828 | g: 12.6 | h: 6.08276\n"
        "Node: (23,22) | f: 22.7056 | g: 19.1 | h: 3.60555\n"
        "Node: (20,24) | f: 22.8 | g: 22.8 | h: 0\n";

    CHECK(buffer.str() == expected);
    const double expectedPSafe[] = {1, 0.9, 0.81, 0.567, 0.567};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 5);
    freePath(path);
}

TEST_CASE("task3_test_017")
{
    // task3/edges3.txt + coords3.txt, lambda = 5, mode Manhattan
    double distMatrix[100][100] = {0};
    double riskMatrix[100][100] = {0};
    int coords[100][2] = {{0}};
    loadRiskEdges("tests/input/task3/edges3.txt", distMatrix, riskMatrix);
    loadCoords2D("tests/input/task3/coords3.txt", coords);

    int start = 30;
    int goal = 73;
    double lambda = 5;
    int mode = 1;

    PathNode *path = findProbabilisticPath(distMatrix, riskMatrix, coords, start, goal, lambda, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: (50,10) | f: 47 | g: 0 | h: 47\n"
        "Node: (44,5) | f: 57.8 | g: 11.8 | h: 46\n"
        "Node: (40,6) | f: 57.35 | g: 16.35 | h: 41\n"
        "Node: (38,15) | f: 58.55 | g: 28.55 | h: 30\n"
        "Node: (35,18) | f: 57.2 | g: 33.2 | h: 24\n"
        "Node: (34,20) | f: 57.35 | g: 36.35 | h: 21\n"
        "Node: (29,22) | f: 58.55 | g: 44.55 | h: 14\n"
        "Node: (27,26) | f: 58.3 | g: 50.3 | h: 8\n"
        "Node: (23,30) | f: 58 | g: 58 | h: 0\n";

    CHECK(buffer.str() == expected);
    const double expectedPSafe[] = {1, 0.5, 0.495, 0.3465, 0.329175, 0.31271625, 0.218901375, 0.20795630625, 0.187160675625};
    int i = 0;
    for (PathNode *p = path; p != nullptr; p = p->next, ++i)
        CHECK(p->pSafe == doctest::Approx(expectedPSafe[i]));
    CHECK(i == 9);
    freePath(path);
}

TEST_SUITE_END();
