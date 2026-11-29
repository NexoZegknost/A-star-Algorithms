#include "doctest.h"
#include "test_utils.h"

using namespace std;

TEST_SUITE_BEGIN("TASK_5");

TEST_CASE("task5_test_001")
{
    // PCB 5x5
    const int m = 5, n = 5;
    int pcbGrid[100][100] = {
        {0, 0, 0, 1, 0}, // 0
        {1, 1, 0, 1, 0}, // 1
        {0, 0, 0, 0, 0}, // 2
        {0, 1, 1, 1, 0}, // 3
        {0, 0, 0, 0, 0} // 4
    };
    double weightMatrix[100][100];

    int startX = 0, startY = 0;
    int exitX = 4, exitY = 0;
    int mode = 1; // Manhattan

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Right | f: 6 | g: 1 | h: 5\n"
          "Node: Down-Right | f: 8 | g: 3 | h: 5\n"
          "Node: Down-Left | f: 8 | g: 5 | h: 3\n"
          "Node: Down-Left | f: 7.5 | g: 6.5 | h: 1\n"
          "Node: Down | f: 8 | g: 8 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 52);
    CHECK(total == doctest::Approx(60.0));
    CHECK(weightMatrix[0][1] == 1);
    CHECK(weightMatrix[1][7] == 1.5);
    CHECK(weightMatrix[24][23] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_002")
{
    // PCB 5x5
    const int m = 5, n = 5;
    int pcbGrid[100][100] = {
        {0, 0, 0, 1, 0}, // 0
        {1, 1, 0, 1, 0}, // 1
        {0, 0, 0, 0, 0}, // 2
        {0, 1, 1, 1, 0}, // 3
        {0, 0, 0, 0, 0} // 4
    };
    double weightMatrix[100][100];

    int startX = 0, startY = 0;
    int exitX = 4, exitY = 0;
    int mode = 2; // Chebyshev

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Right | f: 5 | g: 1 | h: 4\n"
          "Node: Down-Right | f: 6 | g: 3 | h: 3\n"
          "Node: Down-Left | f: 7 | g: 5 | h: 2\n"
          "Node: Down-Left | f: 7.5 | g: 6.5 | h: 1\n"
          "Node: Down | f: 8 | g: 8 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 52);
    CHECK(total == doctest::Approx(60.0));
    CHECK(weightMatrix[0][1] == 1);
    CHECK(weightMatrix[1][7] == 1.5);
    CHECK(weightMatrix[24][23] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_003")
{
    // Duong thang 6x1 -> khong co phat be cong
    const int m = 6, n = 1;
    int pcbGrid[100][100] = {
        {0}, // 0
        {0}, // 1
        {0}, // 2
        {0}, // 3
        {0}, // 4
        {0} // 5
    };
    double weightMatrix[100][100];

    int startX = 0, startY = 0;
    int exitX = 5, exitY = 0;
    int mode = 2; // Chebyshev

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Down | f: 5 | g: 1 | h: 4\n"
          "Node: Down | f: 5 | g: 2 | h: 3\n"
          "Node: Down | f: 5 | g: 3 | h: 2\n"
          "Node: Down | f: 5 | g: 4 | h: 1\n"
          "Node: Down | f: 5 | g: 5 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 10);
    CHECK(total == doctest::Approx(10.0));
    CHECK(weightMatrix[0][1] == 1);
    CHECK(weightMatrix[5][4] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_004")
{
    // Luoi trong 4x4: di cheo 3 lan, khong doi huong
    const int m = 4, n = 4;
    int pcbGrid[100][100] = {
        {0, 0, 0, 0}, // 0
        {0, 0, 0, 0}, // 1
        {0, 0, 0, 0}, // 2
        {0, 0, 0, 0} // 3
    };
    double weightMatrix[100][100];

    int startX = 3, startY = 0;
    int exitX = 0, exitY = 3;
    int mode = 2; // Chebyshev

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Up-Right | f: 3.5 | g: 1.5 | h: 2\n"
          "Node: Up-Right | f: 4 | g: 3 | h: 1\n"
          "Node: Up-Right | f: 4.5 | g: 4.5 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 84);
    CHECK(total == doctest::Approx(102.0));
    CHECK(weightMatrix[0][1] == 1);
    CHECK(weightMatrix[0][5] == 1.5);
    CHECK(weightMatrix[15][14] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_005")
{
    // Vat can doc -> buoc phai be cong
    const int m = 4, n = 4;
    int pcbGrid[100][100] = {
        {0, 0, 1, 0}, // 0
        {0, 0, 1, 0}, // 1
        {0, 0, 1, 0}, // 2
        {0, 0, 0, 0} // 3
    };
    double weightMatrix[100][100];

    int startX = 0, startY = 0;
    int exitX = 0, exitY = 3;
    int mode = 1; // Manhattan

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Down | f: 5 | g: 1 | h: 4\n"
          "Node: Down-Right | f: 7 | g: 3 | h: 4\n"
          "Node: Down-Right | f: 8.5 | g: 4.5 | h: 4\n"
          "Node: Up-Right | f: 8.5 | g: 6.5 | h: 2\n"
          "Node: Up | f: 9 | g: 8 | h: 1\n"
          "Node: Up | f: 9 | g: 9 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 46);
    CHECK(total == doctest::Approx(54.0));
    CHECK(weightMatrix[0][1] == 1);
    CHECK(weightMatrix[0][5] == 1.5);
    CHECK(weightMatrix[15][14] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_006")
{
    // Khong co duong di -> nullptr
    const int m = 3, n = 4;
    int pcbGrid[100][100] = {
        {0, 1, 0, 0}, // 0
        {0, 1, 0, 0}, // 1
        {0, 1, 0, 0} // 2
    };
    double weightMatrix[100][100];

    int startX = 0, startY = 0;
    int exitX = 2, exitY = 3;
    int mode = 1; // Manhattan

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(path == nullptr);
    CHECK(buffer.str() ==
          "Solution Path:\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 26);
    CHECK(total == doctest::Approx(30.0));
    CHECK(weightMatrix[2][3] == 1);
    CHECK(weightMatrix[2][7] == 1.5);
    CHECK(weightMatrix[11][10] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_007")
{
    // start == exit -> nullptr, nhung van xay ma tran
    const int m = 2, n = 3;
    int pcbGrid[100][100] = {
        {0, 0, 0}, // 0
        {0, 0, 0} // 1
    };
    double weightMatrix[100][100];

    int startX = 1, startY = 2;
    int exitX = 1, exitY = 2;
    int mode = 1; // Manhattan

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(path == nullptr);
    CHECK(buffer.str() ==
          "Solution Path:\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 22);
    CHECK(total == doctest::Approx(26.0));
    CHECK(weightMatrix[0][1] == 1);
    CHECK(weightMatrix[0][4] == 1.5);
    CHECK(weightMatrix[5][4] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_008")
{
    // PCB ngau nhien 10x10
    const int m = 10, n = 10;
    int pcbGrid[100][100] = {
        {1, 1, 0, 0, 1, 0, 0, 0, 1, 1}, // 0
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 1
        {0, 0, 1, 0, 0, 0, 0, 0, 0, 1}, // 2
        {0, 0, 0, 0, 0, 0, 1, 1, 0, 1}, // 3
        {0, 0, 0, 0, 0, 1, 1, 0, 0, 0}, // 4
        {0, 0, 0, 1, 0, 0, 0, 0, 1, 0}, // 5
        {0, 0, 0, 0, 1, 0, 1, 0, 0, 0}, // 6
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 7
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 1}, // 8
        {0, 1, 0, 1, 0, 1, 0, 0, 0, 0} // 9
    };
    double weightMatrix[100][100];

    int startX = 0, startY = 5;
    int exitX = 9, exitY = 7;
    int mode = 1; // Manhattan

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Down-Right | f: 10.5 | g: 1.5 | h: 9\n"
          "Node: Down-Right | f: 10 | g: 3 | h: 7\n"
          "Node: Down-Right | f: 11.5 | g: 4.5 | h: 7\n"
          "Node: Down-Left | f: 11.5 | g: 6.5 | h: 5\n"
          "Node: Down | f: 12 | g: 8 | h: 4\n"
          "Node: Down | f: 12 | g: 9 | h: 3\n"
          "Node: Down | f: 12 | g: 10 | h: 2\n"
          "Node: Down | f: 12 | g: 11 | h: 1\n"
          "Node: Down | f: 12 | g: 12 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 442);
    CHECK(total == doctest::Approx(548.0));
    CHECK(weightMatrix[2][3] == 1);
    CHECK(weightMatrix[2][13] == 1.5);
    CHECK(weightMatrix[99][98] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_009")
{
    // PCB ngau nhien 8x8
    const int m = 8, n = 8;
    int pcbGrid[100][100] = {
        {0, 0, 0, 1, 1, 0, 0, 1}, // 0
        {0, 0, 0, 1, 0, 0, 1, 0}, // 1
        {0, 1, 0, 0, 0, 0, 0, 0}, // 2
        {0, 0, 0, 0, 1, 0, 0, 0}, // 3
        {0, 1, 0, 0, 1, 0, 0, 1}, // 4
        {0, 1, 0, 1, 0, 1, 0, 0}, // 5
        {0, 0, 0, 0, 0, 0, 1, 0}, // 6
        {1, 0, 0, 0, 0, 0, 0, 0} // 7
    };
    double weightMatrix[100][100];

    int startX = 3, startY = 6;
    int exitX = 2, exitY = 0;
    int mode = 2; // Chebyshev

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Up-Left | f: 6.5 | g: 1.5 | h: 5\n"
          "Node: Left | f: 7 | g: 3 | h: 4\n"
          "Node: Left | f: 7 | g: 4 | h: 3\n"
          "Node: Left | f: 7 | g: 5 | h: 2\n"
          "Node: Down-Left | f: 8 | g: 7 | h: 1\n"
          "Node: Up-Left | f: 9 | g: 9 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 236);
    CHECK(total == doctest::Approx(291.0));
    CHECK(weightMatrix[0][1] == 1);
    CHECK(weightMatrix[0][9] == 1.5);
    CHECK(weightMatrix[63][62] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_010")
{
    // PCB ngau nhien 5x20
    const int m = 5, n = 20;
    int pcbGrid[100][100] = {
        {0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 0
        {0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 1
        {1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0}, // 2
        {0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0}, // 3
        {0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0} // 4
    };
    double weightMatrix[100][100];

    int startX = 2, startY = 13;
    int exitX = 4, exitY = 0;
    int mode = 1; // Manhattan

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Up-Left | f: 16.5 | g: 1.5 | h: 15\n"
          "Node: Left | f: 17 | g: 3 | h: 14\n"
          "Node: Left | f: 17 | g: 4 | h: 13\n"
          "Node: Left | f: 17 | g: 5 | h: 12\n"
          "Node: Left | f: 17 | g: 6 | h: 11\n"
          "Node: Down-Left | f: 17 | g: 8 | h: 9\n"
          "Node: Left | f: 17.5 | g: 9.5 | h: 8\n"
          "Node: Left | f: 17.5 | g: 10.5 | h: 7\n"
          "Node: Left | f: 17.5 | g: 11.5 | h: 6\n"
          "Node: Left | f: 17.5 | g: 12.5 | h: 5\n"
          "Node: Left | f: 17.5 | g: 13.5 | h: 4\n"
          "Node: Down-Left | f: 17.5 | g: 15.5 | h: 2\n"
          "Node: Down-Left | f: 17 | g: 17 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 414);
    CHECK(total == doctest::Approx(510.0));
    CHECK(weightMatrix[2][3] == 1);
    CHECK(weightMatrix[0][21] == 1.5);
    CHECK(weightMatrix[99][98] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_011")
{
    // PCB ngau nhien 10x10
    const int m = 10, n = 10;
    int pcbGrid[100][100] = {
        {0, 1, 1, 1, 0, 0, 0, 0, 0, 0}, // 0
        {0, 1, 0, 1, 0, 0, 1, 0, 0, 0}, // 1
        {1, 0, 0, 0, 0, 0, 0, 0, 1, 0}, // 2
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0}, // 3
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 4
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 5
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 1}, // 6
        {0, 0, 1, 0, 0, 0, 0, 0, 0, 0}, // 7
        {0, 0, 1, 0, 0, 0, 0, 0, 1, 0}, // 8
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0} // 9
    };
    double weightMatrix[100][100];

    int startX = 9, startY = 9;
    int exitX = 9, exitY = 1;
    int mode = 2; // Chebyshev

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Left | f: 8 | g: 1 | h: 7\n"
          "Node: Left | f: 8 | g: 2 | h: 6\n"
          "Node: Left | f: 8 | g: 3 | h: 5\n"
          "Node: Left | f: 8 | g: 4 | h: 4\n"
          "Node: Up-Left | f: 9 | g: 6 | h: 3\n"
          "Node: Down-Left | f: 10 | g: 8 | h: 2\n"
          "Node: Left | f: 10.5 | g: 9.5 | h: 1\n"
          "Node: Left | f: 10.5 | g: 10.5 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 496);
    CHECK(total == doctest::Approx(613.0));
    CHECK(weightMatrix[4][5] == 1);
    CHECK(weightMatrix[4][15] == 1.5);
    CHECK(weightMatrix[99][98] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_012")
{
    // PCB ngau nhien 10x10
    const int m = 10, n = 10;
    int pcbGrid[100][100] = {
        {1, 0, 0, 0, 1, 0, 1, 1, 1, 1}, // 0
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0}, // 1
        {0, 1, 0, 1, 0, 0, 0, 0, 0, 0}, // 2
        {0, 1, 1, 0, 1, 0, 1, 0, 0, 0}, // 3
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 1}, // 4
        {1, 0, 1, 0, 0, 0, 0, 0, 1, 0}, // 5
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 1}, // 6
        {0, 1, 0, 0, 0, 1, 0, 1, 0, 0}, // 7
        {1, 0, 0, 0, 0, 0, 1, 0, 0, 1}, // 8
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0} // 9
    };
    double weightMatrix[100][100];

    int startX = 9, startY = 8;
    int exitX = 4, exitY = 5;
    int mode = 1; // Manhattan

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Up-Left | f: 7.5 | g: 1.5 | h: 6\n"
          "Node: Up-Left | f: 7 | g: 3 | h: 4\n"
          "Node: Up-Left | f: 6.5 | g: 4.5 | h: 2\n"
          "Node: Up | f: 7 | g: 6 | h: 1\n"
          "Node: Up | f: 7 | g: 7 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 374);
    CHECK(total == doctest::Approx(468.0));
    CHECK(weightMatrix[1][2] == 1);
    CHECK(weightMatrix[1][12] == 1.5);
    CHECK(weightMatrix[99][98] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_013")
{
    // PCB ngau nhien 10x10
    const int m = 10, n = 10;
    int pcbGrid[100][100] = {
        {1, 0, 1, 1, 0, 0, 0, 1, 1, 0}, // 0
        {1, 0, 0, 0, 1, 1, 0, 1, 1, 0}, // 1
        {0, 0, 0, 0, 1, 0, 0, 0, 1, 0}, // 2
        {0, 1, 0, 0, 0, 1, 0, 1, 0, 0}, // 3
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 4
        {0, 1, 0, 1, 1, 0, 0, 0, 0, 0}, // 5
        {0, 1, 0, 0, 1, 0, 0, 0, 1, 0}, // 6
        {0, 1, 0, 1, 0, 0, 0, 0, 0, 1}, // 7
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 8
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0} // 9
    };
    double weightMatrix[100][100];

    int startX = 4, startY = 8;
    int exitX = 9, exitY = 1;
    int mode = 2; // Chebyshev

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Left | f: 7 | g: 1 | h: 6\n"
          "Node: Down-Left | f: 8 | g: 3 | h: 5\n"
          "Node: Down-Left | f: 8.5 | g: 4.5 | h: 4\n"
          "Node: Down-Left | f: 9 | g: 6 | h: 3\n"
          "Node: Down-Left | f: 9.5 | g: 7.5 | h: 2\n"
          "Node: Down-Left | f: 10 | g: 9 | h: 1\n"
          "Node: Left | f: 10.5 | g: 10.5 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 382);
    CHECK(total == doctest::Approx(471.0));
    CHECK(weightMatrix[4][5] == 1);
    CHECK(weightMatrix[1][12] == 1.5);
    CHECK(weightMatrix[99][98] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_014")
{
    // PCB ngau nhien 8x8
    const int m = 8, n = 8;
    int pcbGrid[100][100] = {
        {1, 0, 1, 1, 0, 1, 0, 0}, // 0
        {0, 0, 1, 0, 0, 0, 1, 0}, // 1
        {0, 1, 0, 0, 0, 0, 0, 0}, // 2
        {1, 0, 0, 1, 0, 0, 0, 0}, // 3
        {0, 0, 0, 0, 0, 0, 0, 0}, // 4
        {0, 0, 0, 0, 1, 1, 0, 0}, // 5
        {1, 0, 0, 0, 1, 0, 0, 0}, // 6
        {1, 0, 0, 0, 0, 0, 0, 0} // 7
    };
    double weightMatrix[100][100];

    int startX = 6, startY = 3;
    int exitX = 0, exitY = 7;
    int mode = 1; // Manhattan

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Up | f: 10 | g: 1 | h: 9\n"
          "Node: Up | f: 10 | g: 2 | h: 8\n"
          "Node: Up-Right | f: 10 | g: 4 | h: 6\n"
          "Node: Up-Right | f: 9.5 | g: 5.5 | h: 4\n"
          "Node: Right | f: 10 | g: 7 | h: 3\n"
          "Node: Up-Right | f: 10 | g: 9 | h: 1\n"
          "Node: Up | f: 10.5 | g: 10.5 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 266);
    CHECK(total == doctest::Approx(329.0));
    CHECK(weightMatrix[6][7] == 1);
    CHECK(weightMatrix[4][13] == 1.5);
    CHECK(weightMatrix[63][62] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_015")
{
    // PCB ngau nhien 10x10
    const int m = 10, n = 10;
    int pcbGrid[100][100] = {
        {0, 0, 1, 0, 0, 0, 1, 1, 1, 0}, // 0
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0}, // 1
        {1, 0, 0, 0, 0, 0, 1, 0, 0, 0}, // 2
        {1, 1, 0, 1, 0, 1, 0, 0, 0, 0}, // 3
        {0, 1, 0, 1, 1, 0, 0, 0, 0, 0}, // 4
        {1, 0, 1, 0, 0, 1, 0, 0, 0, 0}, // 5
        {0, 0, 0, 0, 1, 1, 1, 0, 0, 0}, // 6
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0}, // 7
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 8
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0} // 9
    };
    double weightMatrix[100][100];

    int startX = 5, startY = 1;
    int exitX = 4, exitY = 9;
    int mode = 2; // Chebyshev

    PathNode *path = findPCBPath(pcbGrid, m, n, startX, startY, exitX, exitY, weightMatrix, mode);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: Down-Right | f: 8.5 | g: 1.5 | h: 7\n"
          "Node: Right | f: 9 | g: 3 | h: 6\n"
          "Node: Up-Right | f: 10 | g: 5 | h: 5\n"
          "Node: Up-Right | f: 10.5 | g: 6.5 | h: 4\n"
          "Node: Right | f: 11 | g: 8 | h: 3\n"
          "Node: Right | f: 11 | g: 9 | h: 2\n"
          "Node: Right | f: 11 | g: 10 | h: 1\n"
          "Node: Right | f: 11 | g: 11 | h: 0\n");

    // Kiem tra ma tran trong so da duoc xay dung (node = x * n + y)
    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 424);
    CHECK(total == doctest::Approx(526.0));
    CHECK(weightMatrix[0][1] == 1);
    CHECK(weightMatrix[0][11] == 1.5);
    CHECK(weightMatrix[99][98] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_SUITE_END();
