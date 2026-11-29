#include "doctest.h"
#include "test_utils.h"

using namespace std;

TEST_SUITE_BEGIN("TASK_4");

TEST_CASE("task4_test_001")
{
    // Luoi 5x5 dat bang
    const int m = 5, n = 5;
    int mapGrid[100][100] = {
        {0, 0, 1, 0, 0}, // 0
        {0, 1, 0, 0, 1}, // 1
        {0, 0, 0, 1, 0}, // 2
        {1, 0, 1, 0, 0}, // 3
        {0, 0, 0, 0, 0} // 4
    };

    int startX = 4, startY = 0;
    int goalX = 0, goalY = 4;
    int mode = 1; // Manhattan

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Right | f: 8 | g: 1 | h: 7\n"
          "Node: Up | f: 8 | g: 2 | h: 6\n"
          "Node: Up | f: 8 | g: 3 | h: 5\n"
          "Node: Right | f: 8 | g: 4 | h: 4\n"
          "Node: Up | f: 8 | g: 5 | h: 3\n"
          "Node: Right | f: 8 | g: 6 | h: 2\n"
          "Node: Up | f: 8 | g: 7 | h: 1\n"
          "Node: Right | f: 8 | g: 8 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_002")
{
    // Luoi 5x5 dat bang
    const int m = 5, n = 5;
    int mapGrid[100][100] = {
        {0, 0, 1, 0, 0}, // 0
        {0, 1, 0, 0, 1}, // 1
        {0, 0, 0, 1, 0}, // 2
        {1, 0, 1, 0, 0}, // 3
        {0, 0, 0, 0, 0} // 4
    };

    int startX = 4, startY = 0;
    int goalX = 0, goalY = 4;
    int mode = 2; // Chebyshev

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Right | f: 5 | g: 1 | h: 4\n"
          "Node: Up | f: 5 | g: 2 | h: 3\n"
          "Node: Up | f: 6 | g: 3 | h: 3\n"
          "Node: Right | f: 6 | g: 4 | h: 2\n"
          "Node: Up | f: 7 | g: 5 | h: 2\n"
          "Node: Right | f: 7 | g: 6 | h: 1\n"
          "Node: Up | f: 8 | g: 7 | h: 1\n"
          "Node: Right | f: 8 | g: 8 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_003")
{
    // Dam lay 3x3 o giua -> di vong theo vien
    const int m = 5, n = 5;
    int mapGrid[100][100] = {
        {0, 0, 0, 0, 0}, // 0
        {0, 2, 2, 2, 0}, // 1
        {0, 2, 2, 2, 0}, // 2
        {0, 2, 2, 2, 0}, // 3
        {0, 0, 0, 0, 0} // 4
    };

    int startX = 0, startY = 0;
    int goalX = 4, goalY = 4;
    int mode = 1; // Manhattan

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Right | f: 8 | g: 1 | h: 7\n"
          "Node: Right | f: 8 | g: 2 | h: 6\n"
          "Node: Right | f: 8 | g: 3 | h: 5\n"
          "Node: Down-Right | f: 7.5 | g: 4.5 | h: 3\n"
          "Node: Down | f: 7.5 | g: 5.5 | h: 2\n"
          "Node: Down | f: 7.5 | g: 6.5 | h: 1\n"
          "Node: Down | f: 7.5 | g: 7.5 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_004")
{
    // Cam cat goc: (1,2) la vat can -> khong di cheo Up-Left truc tiep
    const int m = 3, n = 3;
    int mapGrid[100][100] = {
        {0, 0, 0}, // 0
        {0, 0, 1}, // 1
        {0, 0, 0} // 2
    };

    int startX = 2, startY = 2;
    int goalX = 1, goalY = 1;
    int mode = 2; // Chebyshev

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Left | f: 2 | g: 1 | h: 1\n"
          "Node: Up | f: 2 | g: 2 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_005")
{
    // Cam cat goc: (2,1) la vat can
    const int m = 3, n = 3;
    int mapGrid[100][100] = {
        {0, 0, 0}, // 0
        {0, 0, 0}, // 1
        {0, 1, 0} // 2
    };

    int startX = 2, startY = 2;
    int goalX = 0, goalY = 0;
    int mode = 1; // Manhattan

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Up | f: 4 | g: 1 | h: 3\n"
          "Node: Up-Left | f: 3.5 | g: 2.5 | h: 1\n"
          "Node: Left | f: 3.5 | g: 3.5 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_006")
{
    // Bi chan hoan toan (cheo bi cam) -> nullptr
    const int m = 3, n = 3;
    int mapGrid[100][100] = {
        {0, 0, 0}, // 0
        {0, 0, 1}, // 1
        {0, 1, 0} // 2
    };

    int startX = 2, startY = 2;
    int goalX = 0, goalY = 0;
    int mode = 1; // Manhattan

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(path == nullptr);
    CHECK(buffer.str() ==
          "Solution Path:\n");

    freePath(path);
}

TEST_CASE("task4_test_007")
{
    // Di qua dam lay (2 + 2 + 2 + 1) vs di vong
    const int m = 3, n = 5;
    int mapGrid[100][100] = {
        {0, 2, 2, 2, 0}, // 0
        {0, 1, 1, 1, 0}, // 1
        {0, 0, 0, 0, 0} // 2
    };

    int startX = 0, startY = 0;
    int goalX = 0, goalY = 4;
    int mode = 2; // Chebyshev

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Right | f: 5 | g: 2 | h: 3\n"
          "Node: Right | f: 6 | g: 4 | h: 2\n"
          "Node: Right | f: 7 | g: 6 | h: 1\n"
          "Node: Right | f: 7 | g: 7 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_008")
{
    // start == goal -> nullptr
    const int m = 3, n = 3;
    int mapGrid[100][100] = {
        {0, 0, 0}, // 0
        {0, 0, 0}, // 1
        {0, 0, 0} // 2
    };

    int startX = 0, startY = 2;
    int goalX = 0, goalY = 2;
    int mode = 2; // Chebyshev

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(path == nullptr);
    CHECK(buffer.str() ==
          "Solution Path:\n");

    freePath(path);
}

TEST_CASE("task4_test_009")
{
    // Luoi ngau nhien 20x20
    const int m = 20, n = 20;
    int mapGrid[100][100] = {
        {0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 1, 1, 1, 2, 0, 0, 2, 2, 0, 2}, // 0
        {0, 0, 1, 1, 0, 0, 0, 2, 0, 0, 1, 0, 0, 1, 2, 0, 0, 1, 2, 1}, // 1
        {0, 2, 0, 0, 1, 1, 0, 1, 2, 1, 2, 2, 0, 0, 0, 2, 0, 0, 1, 0}, // 2
        {1, 2, 0, 0, 2, 0, 0, 2, 1, 0, 0, 1, 0, 0, 2, 0, 0, 0, 0, 0}, // 3
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 2, 1, 2, 0, 1, 2, 2}, // 4
        {0, 2, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 2, 0, 2, 2, 1}, // 5
        {0, 0, 0, 1, 0, 0, 2, 0, 1, 0, 1, 1, 2, 2, 2, 1, 2, 0, 1, 1}, // 6
        {0, 1, 0, 0, 1, 2, 1, 1, 0, 2, 2, 0, 0, 0, 0, 2, 2, 0, 2, 2}, // 7
        {2, 1, 0, 0, 0, 0, 0, 1, 2, 0, 1, 1, 1, 2, 0, 0, 1, 0, 2, 2}, // 8
        {0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0}, // 9
        {0, 1, 0, 1, 0, 1, 0, 1, 0, 2, 0, 2, 2, 1, 0, 1, 2, 0, 0, 0}, // 10
        {0, 0, 0, 0, 2, 0, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0}, // 11
        {0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 2, 1, 0, 1, 0, 0, 0, 0}, // 12
        {0, 1, 1, 2, 0, 0, 0, 0, 1, 2, 0, 2, 0, 0, 0, 2, 0, 0, 1, 1}, // 13
        {1, 0, 2, 2, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 2, 2}, // 14
        {2, 0, 0, 0, 0, 1, 0, 0, 2, 1, 1, 0, 2, 0, 0, 2, 0, 0, 0, 1}, // 15
        {0, 0, 0, 1, 2, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 1, 0, 1, 1, 2}, // 16
        {1, 1, 0, 1, 2, 2, 1, 0, 0, 2, 2, 0, 0, 0, 2, 0, 1, 2, 0, 0}, // 17
        {0, 0, 0, 2, 0, 1, 0, 1, 0, 1, 1, 2, 0, 0, 1, 0, 2, 2, 1, 0}, // 18
        {0, 2, 2, 0, 2, 0, 0, 0, 0, 2, 1, 2, 0, 2, 1, 0, 2, 2, 0, 0} // 19
    };

    int startX = 7, startY = 16;
    int goalX = 0, goalY = 18;
    int mode = 1; // Manhattan

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Up-Right | f: 8.5 | g: 1.5 | h: 7\n"
          "Node: Up-Left | f: 10 | g: 3 | h: 7\n"
          "Node: Up | f: 10 | g: 4 | h: 6\n"
          "Node: Up | f: 10 | g: 5 | h: 5\n"
          "Node: Up | f: 10 | g: 6 | h: 4\n"
          "Node: Up | f: 10 | g: 7 | h: 3\n"
          "Node: Up | f: 11 | g: 9 | h: 2\n"
          "Node: Right | f: 12 | g: 11 | h: 1\n"
          "Node: Right | f: 12 | g: 12 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_010")
{
    // Luoi ngau nhien 10x12
    const int m = 10, n = 12;
    int mapGrid[100][100] = {
        {0, 2, 0, 0, 0, 0, 1, 1, 1, 0, 1, 2}, // 0
        {1, 0, 0, 1, 1, 2, 0, 1, 2, 0, 0, 0}, // 1
        {1, 1, 0, 1, 1, 0, 2, 1, 0, 1, 1, 0}, // 2
        {1, 1, 1, 2, 2, 0, 0, 1, 0, 0, 0, 0}, // 3
        {0, 0, 0, 0, 0, 2, 0, 1, 1, 2, 0, 0}, // 4
        {0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0}, // 5
        {2, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 1}, // 6
        {0, 0, 2, 1, 0, 0, 2, 1, 2, 0, 1, 2}, // 7
        {2, 0, 1, 0, 1, 0, 0, 2, 0, 1, 0, 1}, // 8
        {0, 0, 0, 0, 0, 0, 0, 2, 2, 1, 0, 2} // 9
    };

    int startX = 8, startY = 1;
    int goalX = 6, goalY = 9;
    int mode = 2; // Chebyshev

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Down | f: 9 | g: 1 | h: 8\n"
          "Node: Right | f: 9 | g: 2 | h: 7\n"
          "Node: Right | f: 9 | g: 3 | h: 6\n"
          "Node: Right | f: 9 | g: 4 | h: 5\n"
          "Node: Right | f: 9 | g: 5 | h: 4\n"
          "Node: Up-Right | f: 9.5 | g: 6.5 | h: 3\n"
          "Node: Right | f: 10.5 | g: 8.5 | h: 2\n"
          "Node: Right | f: 11.5 | g: 9.5 | h: 2\n"
          "Node: Up | f: 12.5 | g: 11.5 | h: 1\n"
          "Node: Up-Right | f: 13 | g: 13 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_011")
{
    // Luoi ngau nhien 10x12
    const int m = 10, n = 12;
    int mapGrid[100][100] = {
        {0, 1, 2, 2, 0, 0, 0, 0, 0, 1, 0, 0}, // 0
        {0, 0, 0, 2, 1, 0, 0, 0, 0, 1, 2, 1}, // 1
        {1, 1, 2, 1, 0, 1, 2, 0, 0, 1, 1, 0}, // 2
        {2, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1}, // 3
        {1, 0, 2, 2, 2, 0, 2, 2, 2, 1, 0, 1}, // 4
        {0, 0, 0, 2, 0, 0, 0, 0, 0, 1, 1, 0}, // 5
        {2, 1, 2, 2, 0, 0, 0, 0, 1, 0, 0, 0}, // 6
        {0, 2, 0, 0, 0, 0, 0, 1, 0, 0, 2, 0}, // 7
        {2, 2, 1, 0, 1, 0, 0, 1, 0, 0, 0, 1}, // 8
        {0, 2, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0} // 9
    };

    int startX = 4, startY = 5;
    int goalX = 0, goalY = 4;
    int mode = 1; // Manhattan

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Right | f: 8 | g: 2 | h: 6\n"
          "Node: Right | f: 11 | g: 4 | h: 7\n"
          "Node: Up | f: 11 | g: 5 | h: 6\n"
          "Node: Up | f: 11 | g: 6 | h: 5\n"
          "Node: Up-Left | f: 10.5 | g: 7.5 | h: 3\n"
          "Node: Up-Left | f: 10 | g: 9 | h: 1\n"
          "Node: Left | f: 10 | g: 10 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_012")
{
    // Luoi ngau nhien 10x12
    const int m = 10, n = 12;
    int mapGrid[100][100] = {
        {0, 0, 1, 2, 2, 0, 0, 0, 2, 0, 2, 1}, // 0
        {0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1}, // 1
        {0, 0, 0, 1, 0, 1, 0, 0, 1, 1, 0, 0}, // 2
        {0, 0, 0, 0, 0, 2, 1, 1, 0, 0, 1, 1}, // 3
        {0, 1, 0, 2, 0, 1, 2, 0, 0, 1, 2, 1}, // 4
        {1, 0, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0}, // 5
        {0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0}, // 6
        {0, 2, 2, 2, 0, 2, 0, 1, 2, 0, 1, 0}, // 7
        {1, 0, 0, 0, 2, 1, 1, 2, 1, 1, 0, 0}, // 8
        {0, 2, 0, 0, 1, 0, 2, 0, 2, 0, 0, 1} // 9
    };

    int startX = 2, startY = 0;
    int goalX = 6, goalY = 6;
    int mode = 2; // Chebyshev

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Right | f: 6 | g: 1 | h: 5\n"
          "Node: Down-Right | f: 6.5 | g: 2.5 | h: 4\n"
          "Node: Right | f: 6.5 | g: 3.5 | h: 3\n"
          "Node: Down-Right | f: 7 | g: 5 | h: 2\n"
          "Node: Down | f: 9 | g: 7 | h: 2\n"
          "Node: Down | f: 10 | g: 8 | h: 2\n"
          "Node: Right | f: 10 | g: 9 | h: 1\n"
          "Node: Right | f: 10 | g: 10 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_013")
{
    // Luoi ngau nhien 10x12
    const int m = 10, n = 12;
    int mapGrid[100][100] = {
        {0, 1, 1, 0, 2, 2, 1, 1, 0, 2, 0, 2}, // 0
        {1, 0, 0, 2, 0, 2, 1, 0, 0, 0, 0, 1}, // 1
        {0, 2, 2, 0, 0, 1, 1, 0, 0, 1, 0, 0}, // 2
        {0, 0, 1, 0, 0, 0, 2, 1, 2, 1, 2, 2}, // 3
        {0, 1, 0, 0, 2, 1, 1, 2, 0, 0, 0, 2}, // 4
        {1, 2, 1, 0, 1, 0, 2, 2, 0, 0, 0, 0}, // 5
        {0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0}, // 6
        {0, 2, 0, 0, 1, 1, 0, 2, 1, 0, 0, 2}, // 7
        {2, 1, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0}, // 8
        {0, 0, 2, 0, 0, 0, 0, 0, 1, 0, 2, 2} // 9
    };

    int startX = 2, startY = 4;
    int goalX = 6, goalY = 6;
    int mode = 1; // Manhattan

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Down | f: 6 | g: 1 | h: 5\n"
          "Node: Down-Left | f: 7.5 | g: 2.5 | h: 5\n"
          "Node: Down | f: 7.5 | g: 3.5 | h: 4\n"
          "Node: Down | f: 7.5 | g: 4.5 | h: 3\n"
          "Node: Right | f: 7.5 | g: 5.5 | h: 2\n"
          "Node: Right | f: 7.5 | g: 6.5 | h: 1\n"
          "Node: Right | f: 8.5 | g: 8.5 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_014")
{
    // Luoi ngau nhien 15x15
    const int m = 15, n = 15;
    int mapGrid[100][100] = {
        {0, 1, 1, 0, 0, 2, 0, 0, 0, 0, 0, 1, 1, 0, 0}, // 0
        {2, 0, 2, 0, 2, 0, 0, 0, 1, 2, 0, 2, 0, 0, 0}, // 1
        {2, 2, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 2, 2, 1}, // 2
        {2, 2, 0, 1, 1, 0, 2, 0, 0, 1, 2, 2, 0, 0, 0}, // 3
        {0, 1, 0, 1, 0, 2, 0, 0, 0, 0, 2, 2, 2, 2, 0}, // 4
        {1, 2, 0, 2, 1, 0, 0, 1, 0, 2, 2, 2, 1, 0, 2}, // 5
        {0, 0, 0, 0, 0, 2, 0, 1, 2, 1, 2, 0, 2, 0, 1}, // 6
        {1, 0, 2, 0, 1, 2, 0, 0, 0, 0, 0, 1, 1, 1, 2}, // 7
        {0, 2, 1, 2, 0, 1, 2, 0, 1, 0, 1, 2, 0, 2, 0}, // 8
        {2, 2, 2, 0, 2, 0, 1, 0, 1, 2, 0, 1, 0, 2, 0}, // 9
        {2, 0, 0, 1, 2, 2, 0, 1, 1, 0, 2, 0, 0, 0, 1}, // 10
        {0, 2, 0, 1, 0, 0, 1, 2, 2, 0, 0, 0, 1, 1, 2}, // 11
        {2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 1, 2, 0, 2, 0}, // 12
        {1, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0}, // 13
        {0, 1, 1, 0, 1, 1, 1, 0, 0, 2, 1, 2, 0, 0, 2} // 14
    };

    int startX = 10, startY = 9;
    int goalX = 10, goalY = 5;
    int mode = 2; // Chebyshev

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Down | f: 5 | g: 1 | h: 4\n"
          "Node: Down-Left | f: 5.5 | g: 2.5 | h: 3\n"
          "Node: Left | f: 5.5 | g: 3.5 | h: 2\n"
          "Node: Left | f: 6.5 | g: 4.5 | h: 2\n"
          "Node: Left | f: 7.5 | g: 5.5 | h: 2\n"
          "Node: Up | f: 7.5 | g: 6.5 | h: 1\n"
          "Node: Up | f: 8.5 | g: 8.5 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_015")
{
    // Luoi ngau nhien 20x20
    const int m = 20, n = 20;
    int mapGrid[100][100] = {
        {2, 0, 0, 0, 0, 0, 0, 1, 0, 1, 2, 1, 0, 0, 0, 0, 0, 1, 0, 0}, // 0
        {0, 1, 0, 0, 1, 1, 0, 2, 0, 0, 1, 0, 2, 0, 0, 0, 1, 2, 0, 2}, // 1
        {1, 1, 0, 1, 0, 0, 0, 0, 1, 2, 0, 0, 0, 2, 0, 2, 0, 2, 0, 0}, // 2
        {0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 2, 0, 0, 2, 2, 0, 0, 1, 0}, // 3
        {0, 0, 0, 0, 0, 0, 0, 2, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 2}, // 4
        {0, 0, 1, 0, 2, 1, 0, 0, 0, 2, 0, 1, 0, 1, 1, 0, 1, 0, 2, 0}, // 5
        {1, 0, 0, 0, 2, 2, 2, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 2}, // 6
        {0, 0, 0, 0, 2, 2, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 2, 0, 0, 1}, // 7
        {0, 2, 0, 0, 1, 0, 0, 1, 2, 2, 0, 0, 0, 0, 0, 0, 1, 0, 1, 2}, // 8
        {0, 0, 1, 1, 0, 0, 1, 2, 0, 0, 0, 0, 2, 2, 2, 0, 0, 2, 2, 0}, // 9
        {0, 0, 1, 1, 0, 2, 1, 2, 0, 0, 2, 2, 0, 0, 2, 2, 1, 2, 0, 1}, // 10
        {1, 2, 0, 1, 0, 0, 0, 0, 0, 1, 2, 2, 0, 1, 0, 2, 0, 2, 0, 1}, // 11
        {0, 1, 0, 2, 2, 0, 0, 0, 0, 1, 0, 0, 2, 1, 0, 1, 0, 0, 1, 2}, // 12
        {2, 0, 0, 0, 0, 1, 0, 2, 1, 1, 2, 0, 2, 0, 0, 2, 0, 0, 0, 1}, // 13
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 2, 0, 0, 0, 2, 2, 1}, // 14
        {1, 0, 1, 0, 0, 0, 2, 2, 2, 0, 1, 1, 1, 2, 0, 0, 2, 0, 0, 0}, // 15
        {0, 0, 0, 1, 1, 1, 0, 2, 0, 0, 0, 1, 1, 0, 2, 1, 0, 1, 1, 2}, // 16
        {0, 2, 2, 0, 1, 0, 2, 0, 0, 1, 1, 0, 1, 0, 2, 2, 2, 2, 0, 0}, // 17
        {2, 0, 0, 1, 0, 1, 0, 0, 0, 1, 1, 0, 2, 1, 0, 2, 2, 0, 0, 2}, // 18
        {2, 1, 1, 0, 0, 0, 2, 0, 0, 0, 1, 1, 0, 1, 0, 2, 0, 2, 1, 1} // 19
    };

    int startX = 7, startY = 5;
    int goalX = 18, goalY = 19;
    int mode = 1; // Manhattan

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Right | f: 26 | g: 2 | h: 24\n"
          "Node: Right | f: 26 | g: 3 | h: 23\n"
          "Node: Right | f: 26 | g: 4 | h: 22\n"
          "Node: Right | f: 26 | g: 5 | h: 21\n"
          "Node: Down-Right | f: 25.5 | g: 6.5 | h: 19\n"
          "Node: Down-Right | f: 25 | g: 8 | h: 17\n"
          "Node: Down-Right | f: 24.5 | g: 9.5 | h: 15\n"
          "Node: Right | f: 24.5 | g: 10.5 | h: 14\n"
          "Node: Right | f: 25.5 | g: 12.5 | h: 13\n"
          "Node: Down | f: 25.5 | g: 13.5 | h: 12\n"
          "Node: Down | f: 25.5 | g: 14.5 | h: 11\n"
          "Node: Down | f: 25.5 | g: 15.5 | h: 10\n"
          "Node: Down-Right | f: 25 | g: 17 | h: 8\n"
          "Node: Right | f: 25 | g: 18 | h: 7\n"
          "Node: Down-Right | f: 24.5 | g: 19.5 | h: 5\n"
          "Node: Right | f: 24.5 | g: 20.5 | h: 4\n"
          "Node: Right | f: 24.5 | g: 21.5 | h: 3\n"
          "Node: Down | f: 25.5 | g: 23.5 | h: 2\n"
          "Node: Down | f: 25.5 | g: 24.5 | h: 1\n"
          "Node: Down | f: 26.5 | g: 26.5 | h: 0\n");

    freePath(path);
}

TEST_CASE("task4_test_016")
{
    // Luoi ngau nhien 20x20
    const int m = 20, n = 20;
    int mapGrid[100][100] = {
        {1, 0, 0, 0, 0, 2, 0, 1, 0, 0, 0, 1, 0, 1, 0, 2, 1, 0, 0, 1}, // 0
        {1, 0, 2, 0, 1, 2, 0, 2, 1, 0, 1, 2, 1, 0, 0, 0, 0, 2, 1, 0}, // 1
        {1, 2, 0, 1, 1, 0, 1, 0, 0, 2, 0, 2, 1, 1, 1, 0, 0, 0, 1, 2}, // 2
        {0, 1, 0, 0, 2, 0, 1, 1, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 2, 0}, // 3
        {0, 2, 1, 0, 2, 0, 0, 0, 0, 1, 0, 2, 0, 0, 0, 1, 1, 0, 0, 2}, // 4
        {2, 2, 0, 0, 2, 0, 0, 0, 1, 2, 0, 0, 2, 0, 2, 0, 1, 0, 0, 2}, // 5
        {0, 0, 0, 0, 0, 0, 2, 0, 2, 0, 0, 0, 2, 0, 0, 2, 0, 0, 2, 1}, // 6
        {0, 2, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 2, 0, 1, 1}, // 7
        {0, 0, 2, 1, 2, 1, 0, 2, 0, 2, 1, 0, 0, 0, 2, 0, 2, 0, 1, 1}, // 8
        {1, 2, 0, 2, 0, 0, 0, 0, 0, 0, 2, 1, 0, 0, 2, 1, 0, 2, 2, 0}, // 9
        {0, 0, 0, 0, 0, 0, 0, 1, 1, 2, 1, 1, 0, 0, 0, 0, 0, 1, 0, 2}, // 10
        {0, 0, 0, 0, 0, 1, 2, 1, 0, 1, 2, 2, 0, 2, 0, 2, 0, 2, 1, 0}, // 11
        {0, 2, 2, 0, 1, 1, 0, 2, 2, 0, 0, 2, 0, 2, 1, 0, 2, 2, 0, 0}, // 12
        {0, 2, 2, 1, 0, 0, 2, 2, 0, 0, 0, 2, 0, 0, 2, 1, 0, 2, 0, 0}, // 13
        {0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 1, 0, 2, 0}, // 14
        {1, 1, 0, 1, 1, 1, 0, 0, 2, 0, 0, 0, 0, 2, 1, 0, 0, 0, 1, 0}, // 15
        {2, 0, 0, 0, 0, 0, 0, 0, 1, 0, 2, 0, 0, 0, 0, 2, 0, 1, 1, 1}, // 16
        {2, 0, 2, 2, 0, 2, 2, 1, 0, 1, 0, 2, 0, 0, 0, 2, 1, 1, 2, 0}, // 17
        {0, 0, 0, 2, 1, 0, 0, 0, 0, 2, 1, 1, 2, 0, 0, 2, 1, 0, 2, 0}, // 18
        {0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 2, 0, 0, 0, 1, 2, 0, 2, 0, 1} // 19
    };

    int startX = 19, startY = 11;
    int goalX = 1, goalY = 5;
    int mode = 2; // Chebyshev

    PathNode *path = findGamePath(mapGrid, m, n, startX, startY, goalX, goalY, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Right | f: 19 | g: 1 | h: 18\n"
          "Node: Up-Right | f: 19.5 | g: 2.5 | h: 17\n"
          "Node: Up | f: 19.5 | g: 3.5 | h: 16\n"
          "Node: Up | f: 19.5 | g: 4.5 | h: 15\n"
          "Node: Up-Left | f: 20 | g: 6 | h: 14\n"
          "Node: Up-Left | f: 20.5 | g: 7.5 | h: 13\n"
          "Node: Up-Left | f: 21 | g: 9 | h: 12\n"
          "Node: Left | f: 22 | g: 10 | h: 12\n"
          "Node: Left | f: 23 | g: 11 | h: 12\n"
          "Node: Left | f: 25 | g: 13 | h: 12\n"
          "Node: Up-Left | f: 25.5 | g: 14.5 | h: 11\n"
          "Node: Up | f: 26.5 | g: 16.5 | h: 10\n"
          "Node: Up | f: 26.5 | g: 17.5 | h: 9\n"
          "Node: Up | f: 26.5 | g: 18.5 | h: 8\n"
          "Node: Up | f: 26.5 | g: 19.5 | h: 7\n"
          "Node: Up | f: 26.5 | g: 20.5 | h: 6\n"
          "Node: Up-Left | f: 27 | g: 22 | h: 5\n"
          "Node: Up | f: 27 | g: 23 | h: 4\n"
          "Node: Up | f: 27 | g: 24 | h: 3\n"
          "Node: Up | f: 27 | g: 25 | h: 2\n"
          "Node: Up | f: 27 | g: 26 | h: 1\n"
          "Node: Up | f: 28 | g: 28 | h: 0\n");

    freePath(path);
}

TEST_SUITE_END();
