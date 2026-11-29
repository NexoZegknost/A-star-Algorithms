#include "doctest.h"
#include "test_utils.h"

using namespace std;

TEST_SUITE_BEGIN("TASK_1");

TEST_CASE("task1_test_001")
{
    // Mang mesh doi xung co ban
    double weightMatrix[100][100] = {
        {0, 3, 1, 0, 0}, // 0
        {3, 0, 0, 2, 1}, // 1
        {1, 0, 0, 4, 0}, // 2
        {0, 2, 4, 0, 1}, // 3
        {0, 1, 0, 1, 0} // 4
    };

    int start = 0;
    int goal = 4;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: 0 | f: 2 | g: 0 | h: 2\n"
          "Node: 1 | f: 4.3 | g: 3.3 | h: 1\n"
          "Node: 4 | f: 4.5 | g: 4.5 | h: 0\n");

    freePath(path);
}

TEST_CASE("task1_test_002")
{
    // Hai tuyen cung latency, node 2 bi nghen (degree cao) -> chon qua node 1
    double weightMatrix[100][100] = {
        {0, 1, 1, 0, 0, 0, 0}, // 0
        {1, 0, 0, 0, 0, 0, 1}, // 1
        {1, 0, 0, 2, 2, 2, 1}, // 2
        {0, 0, 2, 0, 0, 0, 0}, // 3
        {0, 0, 2, 0, 0, 0, 0}, // 4
        {0, 0, 2, 0, 0, 0, 0}, // 5
        {0, 1, 1, 0, 0, 0, 0} // 6
    };

    int start = 0;
    int goal = 6;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: 0 | f: 2 | g: 0 | h: 2\n"
          "Node: 1 | f: 2.2 | g: 1.2 | h: 1\n"
          "Node: 6 | f: 2.4 | g: 2.4 | h: 0\n");

    freePath(path);
}

TEST_CASE("task1_test_003")
{
    // Chuoi tuyen tinh
    double weightMatrix[100][100] = {
        {0, 1.5, 0, 0, 0, 0, 0}, // 0
        {1.5, 0, 2, 0, 0, 0, 0}, // 1
        {0, 2, 0, 0.5, 0, 0, 0}, // 2
        {0, 0, 0.5, 0, 3, 0, 0}, // 3
        {0, 0, 0, 3, 0, 1, 0}, // 4
        {0, 0, 0, 0, 1, 0, 2.5}, // 5
        {0, 0, 0, 0, 0, 2.5, 0} // 6
    };

    int start = 0;
    int goal = 6;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: 0 | f: 3 | g: 0 | h: 3\n"
          "Node: 1 | f: 4.2 | g: 1.7 | h: 2.5\n"
          "Node: 2 | f: 5.9 | g: 3.9 | h: 2\n"
          "Node: 3 | f: 6.1 | g: 4.6 | h: 1.5\n"
          "Node: 4 | f: 8.8 | g: 7.8 | h: 1\n"
          "Node: 5 | f: 9.5 | g: 9 | h: 0.5\n"
          "Node: 6 | f: 11.6 | g: 11.6 | h: 0\n");

    freePath(path);
}

TEST_CASE("task1_test_004")
{
    // start == goal
    double weightMatrix[100][100] = {
        {0, 2, 0, 0}, // 0
        {2, 0, 1, 0}, // 1
        {0, 1, 0, 3}, // 2
        {0, 0, 3, 0} // 3
    };

    int start = 2;
    int goal = 2;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: 2 | f: 0 | g: 0 | h: 0\n");

    freePath(path);
}

TEST_CASE("task1_test_005")
{
    // Khong co duong di -> nullptr
    double weightMatrix[100][100] = {
        {0, 4, 0, 0, 0, 0, 0}, // 0
        {4, 0, 2, 0, 0, 0, 0}, // 1
        {0, 2, 0, 0, 0, 0, 0}, // 2
        {0, 0, 0, 0, 1, 0, 0}, // 3
        {0, 0, 0, 1, 0, 3, 0}, // 4
        {0, 0, 0, 0, 3, 0, 1}, // 5
        {0, 0, 0, 0, 0, 1, 0} // 6
    };

    int start = 1;
    int goal = 6;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(path == nullptr);
    CHECK(buffer.str() ==
          "Solution Path:\n");

    freePath(path);
}

TEST_CASE("task1_test_006")
{
    // Ma tran co huong (khong doi xung); degree = so canh di ra (theo LMS)
    double weightMatrix[100][100] = {
        {0, 1, 2, 0, 0}, // 0
        {0, 0, 0, 0, 4}, // 1
        {0, 0, 0, 1, 0}, // 2
        {0, 0, 0, 0, 1}, // 3
        {2, 0, 0, 0, 0} // 4
    };

    int start = 0;
    int goal = 4;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: 0 | f: 2 | g: 0 | h: 2\n"
          "Node: 2 | f: 4.1 | g: 2.1 | h: 2\n"
          "Node: 3 | f: 4.2 | g: 3.2 | h: 1\n"
          "Node: 4 | f: 4.3 | g: 4.3 | h: 0\n");

    freePath(path);
}

TEST_CASE("task1_test_007")
{
    // Node 3 la hub (degree 6) nhung tuyen qua hub van re hon tuyen vong 0-4-5-6
    double weightMatrix[100][100] = {
        {0, 0, 0, 0.5, 1, 0, 0}, // 0
        {0, 0, 0, 1, 0, 0, 0}, // 1
        {0, 0, 0, 1, 0, 0, 0}, // 2
        {0.5, 1, 1, 0, 1, 1, 0.5}, // 3
        {1, 0, 0, 1, 0, 1, 0}, // 4
        {0, 0, 0, 1, 1, 0, 1}, // 5
        {0, 0, 0, 0.5, 0, 1, 0} // 6
    };

    int start = 0;
    int goal = 6;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: 0 | f: 1 | g: 0 | h: 1\n"
          "Node: 3 | f: 1.6 | g: 1.1 | h: 0.5\n"
          "Node: 6 | f: 1.8 | g: 1.8 | h: 0\n");

    freePath(path);
}

TEST_CASE("task1_test_008")
{
    // Trong so thuc, di nguoc chieu
    double weightMatrix[100][100] = {
        {0, 1.5, 0, 3.5, 0}, // 0
        {1.5, 0, 0.5, 2, 0}, // 1
        {0, 0.5, 0, 0, 2.5}, // 2
        {3.5, 2, 0, 0, 0.5}, // 3
        {0, 0, 2.5, 0.5, 0} // 4
    };

    int start = 4;
    int goal = 0;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: 4 | f: 1 | g: 0 | h: 1\n"
          "Node: 3 | f: 1.3 | g: 0.8 | h: 0.5\n"
          "Node: 0 | f: 4.5 | g: 4.5 | h: 0\n");

    freePath(path);
}

TEST_CASE("task1_test_009")
{
    // task1/mesh1.txt: 80 node, 160 canh vo huong
    double weightMatrix[100][100] = {0};
    loadUndirectedEdges("tests/input/task1/mesh1.txt", weightMatrix);

    int start = 23;
    int goal = 1;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: 23 | f: 2.5 | g: 0 | h: 2.5\n"
        "Node: 71 | f: 4.5 | g: 2.5 | h: 2\n"
        "Node: 26 | f: 6.2 | g: 4.7 | h: 1.5\n"
        "Node: 53 | f: 7.7 | g: 6.7 | h: 1\n"
        "Node: 65 | f: 8.5 | g: 8 | h: 0.5\n"
        "Node: 1 | f: 10.2 | g: 10.2 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task1_test_010")
{
    // task1/mesh2.txt: 50 node, 140 canh vo huong
    double weightMatrix[100][100] = {0};
    loadUndirectedEdges("tests/input/task1/mesh2.txt", weightMatrix);

    int start = 17;
    int goal = 5;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: 17 | f: 1.5 | g: 0 | h: 1.5\n"
        "Node: 36 | f: 2.7 | g: 1.2 | h: 1.5\n"
        "Node: 43 | f: 3.9 | g: 2.9 | h: 1\n"
        "Node: 19 | f: 6.7 | g: 6.2 | h: 0.5\n"
        "Node: 5 | f: 8.7 | g: 8.7 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task1_test_011")
{
    // task1/mesh3.txt: 30 node, 54 canh vo huong
    double weightMatrix[100][100] = {0};
    loadUndirectedEdges("tests/input/task1/mesh3.txt", weightMatrix);

    int start = 23;
    int goal = 4;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: 23 | f: 1.5 | g: 0 | h: 1.5\n"
        "Node: 29 | f: 2.7 | g: 1.7 | h: 1\n"
        "Node: 17 | f: 4.3 | g: 3.8 | h: 0.5\n"
        "Node: 4 | f: 5.2 | g: 5.2 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task1_test_012")
{
    // task1/mesh4.txt: 50 node, 140 canh vo huong
    double weightMatrix[100][100] = {0};
    loadUndirectedEdges("tests/input/task1/mesh4.txt", weightMatrix);

    int start = 0;
    int goal = 10;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: 0 | f: 1 | g: 0 | h: 1\n"
        "Node: 2 | f: 2.6 | g: 2.1 | h: 0.5\n"
        "Node: 10 | f: 3.9 | g: 3.9 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task1_test_013")
{
    // task1/mesh5.txt: 100 node, 290 canh vo huong
    double weightMatrix[100][100] = {0};
    loadUndirectedEdges("tests/input/task1/mesh5.txt", weightMatrix);

    int start = 12;
    int goal = 28;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: 12 | f: 1 | g: 0 | h: 1\n"
        "Node: 52 | f: 1.9 | g: 1.4 | h: 0.5\n"
        "Node: 28 | f: 2.4 | g: 2.4 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task1_test_014")
{
    // task1/mesh6.txt: 60 node, 222 canh vo huong
    double weightMatrix[100][100] = {0};
    loadUndirectedEdges("tests/input/task1/mesh6.txt", weightMatrix);

    int start = 10;
    int goal = 53;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: 10 | f: 1 | g: 0 | h: 1\n"
        "Node: 47 | f: 3.1 | g: 2.1 | h: 1\n"
        "Node: 5 | f: 4.7 | g: 4.2 | h: 0.5\n"
        "Node: 53 | f: 5.8 | g: 5.8 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task1_test_015")
{
    // task1/mesh7.txt: 60 node, 168 canh vo huong
    double weightMatrix[100][100] = {0};
    loadUndirectedEdges("tests/input/task1/mesh7.txt", weightMatrix);

    int start = 44;
    int goal = 53;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: 44 | f: 1 | g: 0 | h: 1\n"
        "Node: 3 | f: 4.4 | g: 3.9 | h: 0.5\n"
        "Node: 53 | f: 5.8 | g: 5.8 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task1_test_016")
{
    // task1/mesh8.txt: 50 node, 95 canh vo huong
    double weightMatrix[100][100] = {0};
    loadUndirectedEdges("tests/input/task1/mesh8.txt", weightMatrix);

    int start = 34;
    int goal = 10;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: 34 | f: 1.5 | g: 0 | h: 1.5\n"
        "Node: 42 | f: 4 | g: 2 | h: 2\n"
        "Node: 20 | f: 5.1 | g: 3.6 | h: 1.5\n"
        "Node: 16 | f: 5.8 | g: 4.8 | h: 1\n"
        "Node: 33 | f: 6.5 | g: 6 | h: 0.5\n"
        "Node: 10 | f: 6.8 | g: 6.8 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task1_test_017")
{
    // task1/mesh9.txt: 80 node, 152 canh vo huong
    double weightMatrix[100][100] = {0};
    loadUndirectedEdges("tests/input/task1/mesh9.txt", weightMatrix);

    int start = 48;
    int goal = 33;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: 48 | f: 2.5 | g: 0 | h: 2.5\n"
        "Node: 40 | f: 4.2 | g: 2.2 | h: 2\n"
        "Node: 36 | f: 6.3 | g: 4.8 | h: 1.5\n"
        "Node: 69 | f: 9.5 | g: 8.5 | h: 1\n"
        "Node: 38 | f: 11.4 | g: 10.9 | h: 0.5\n"
        "Node: 33 | f: 11.8 | g: 11.8 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_CASE("task1_test_018")
{
    // task1/mesh10.txt: 100 node, 290 canh vo huong
    double weightMatrix[100][100] = {0};
    loadUndirectedEdges("tests/input/task1/mesh10.txt", weightMatrix);

    int start = 55;
    int goal = 4;

    PathNode *path = findMeshPath(weightMatrix, start, goal);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    std::string expected =
        "Solution Path:\n"
        "Node: 55 | f: 2 | g: 0 | h: 2\n"
        "Node: 5 | f: 4.3 | g: 2.8 | h: 1.5\n"
        "Node: 45 | f: 7.2 | g: 5.7 | h: 1.5\n"
        "Node: 68 | f: 7.7 | g: 6.7 | h: 1\n"
        "Node: 85 | f: 8.4 | g: 7.9 | h: 0.5\n"
        "Node: 4 | f: 9.1 | g: 9.1 | h: 0\n";

    CHECK(buffer.str() == expected);
    freePath(path);
}

TEST_SUITE_END();
