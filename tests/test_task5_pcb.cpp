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
          "Node: (0, 0) | f: 4 | g: 0 | h: 4\n"
          "Node: (0, 1) | f: 6 | g: 1 | h: 5\n"
          "Node: (1, 2) | f: 8 | g: 3 | h: 5\n"
          "Node: (2, 1) | f: 8 | g: 5 | h: 3\n"
          "Node: (3, 0) | f: 7.5 | g: 6.5 | h: 1\n"
          "Node: (4, 0) | f: 8 | g: 8 | h: 0\n");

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
    CHECK(weightMatrix[1][7] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (0, 0) | f: 4 | g: 0 | h: 4\n"
          "Node: (0, 1) | f: 5 | g: 1 | h: 4\n"
          "Node: (1, 2) | f: 6 | g: 3 | h: 3\n"
          "Node: (2, 1) | f: 7 | g: 5 | h: 2\n"
          "Node: (3, 0) | f: 7.5 | g: 6.5 | h: 1\n"
          "Node: (4, 0) | f: 8 | g: 8 | h: 0\n");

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
    CHECK(weightMatrix[1][7] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (0, 0) | f: 5 | g: 0 | h: 5\n"
          "Node: (1, 0) | f: 5 | g: 1 | h: 4\n"
          "Node: (2, 0) | f: 5 | g: 2 | h: 3\n"
          "Node: (3, 0) | f: 5 | g: 3 | h: 2\n"
          "Node: (4, 0) | f: 5 | g: 4 | h: 1\n"
          "Node: (5, 0) | f: 5 | g: 5 | h: 0\n");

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
    // Luoi trong 4x4: chi di 4 huong (bat buoc re)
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
          "Node: (3, 0) | f: 3 | g: 0 | h: 3\n"
          "Node: (2, 1) | f: 3.5 | g: 1.5 | h: 2\n"
          "Node: (1, 2) | f: 4 | g: 3 | h: 1\n"
          "Node: (0, 3) | f: 4.5 | g: 4.5 | h: 0\n");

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
    CHECK(weightMatrix[0][5] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (0, 0) | f: 3 | g: 0 | h: 3\n"
          "Node: (1, 0) | f: 5 | g: 1 | h: 4\n"
          "Node: (2, 1) | f: 7 | g: 3 | h: 4\n"
          "Node: (3, 2) | f: 8.5 | g: 4.5 | h: 4\n"
          "Node: (2, 3) | f: 8.5 | g: 6.5 | h: 2\n"
          "Node: (1, 3) | f: 9 | g: 8 | h: 1\n"
          "Node: (0, 3) | f: 9 | g: 9 | h: 0\n");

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
    CHECK(weightMatrix[0][5] == 1.5); // 8 huong: canh cheo = 1.5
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
    CHECK(weightMatrix[2][7] == 1.5); // 8 huong: canh cheo = 1.5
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
    CHECK(weightMatrix[0][4] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (0, 5) | f: 11 | g: 0 | h: 11\n"
          "Node: (1, 6) | f: 10.5 | g: 1.5 | h: 9\n"
          "Node: (2, 7) | f: 10 | g: 3 | h: 7\n"
          "Node: (3, 8) | f: 11.5 | g: 4.5 | h: 7\n"
          "Node: (4, 7) | f: 11.5 | g: 6.5 | h: 5\n"
          "Node: (5, 7) | f: 12 | g: 8 | h: 4\n"
          "Node: (6, 7) | f: 12 | g: 9 | h: 3\n"
          "Node: (7, 7) | f: 12 | g: 10 | h: 2\n"
          "Node: (8, 7) | f: 12 | g: 11 | h: 1\n"
          "Node: (9, 7) | f: 12 | g: 12 | h: 0\n");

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
    CHECK(weightMatrix[2][13] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (3, 6) | f: 6 | g: 0 | h: 6\n"
          "Node: (2, 5) | f: 6.5 | g: 1.5 | h: 5\n"
          "Node: (2, 4) | f: 7 | g: 3 | h: 4\n"
          "Node: (2, 3) | f: 7 | g: 4 | h: 3\n"
          "Node: (2, 2) | f: 7 | g: 5 | h: 2\n"
          "Node: (3, 1) | f: 8 | g: 7 | h: 1\n"
          "Node: (2, 0) | f: 9 | g: 9 | h: 0\n");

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
    CHECK(weightMatrix[0][9] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (2, 13) | f: 15 | g: 0 | h: 15\n"
          "Node: (1, 12) | f: 16.5 | g: 1.5 | h: 15\n"
          "Node: (1, 11) | f: 17 | g: 3 | h: 14\n"
          "Node: (1, 10) | f: 17 | g: 4 | h: 13\n"
          "Node: (1, 9) | f: 17 | g: 5 | h: 12\n"
          "Node: (1, 8) | f: 17 | g: 6 | h: 11\n"
          "Node: (2, 7) | f: 17 | g: 8 | h: 9\n"
          "Node: (2, 6) | f: 17.5 | g: 9.5 | h: 8\n"
          "Node: (2, 5) | f: 17.5 | g: 10.5 | h: 7\n"
          "Node: (2, 4) | f: 17.5 | g: 11.5 | h: 6\n"
          "Node: (2, 3) | f: 17.5 | g: 12.5 | h: 5\n"
          "Node: (2, 2) | f: 17.5 | g: 13.5 | h: 4\n"
          "Node: (3, 1) | f: 17.5 | g: 15.5 | h: 2\n"
          "Node: (4, 0) | f: 17 | g: 17 | h: 0\n");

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
    CHECK(weightMatrix[0][21] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (9, 9) | f: 8 | g: 0 | h: 8\n"
          "Node: (9, 8) | f: 8 | g: 1 | h: 7\n"
          "Node: (9, 7) | f: 8 | g: 2 | h: 6\n"
          "Node: (9, 6) | f: 8 | g: 3 | h: 5\n"
          "Node: (9, 5) | f: 8 | g: 4 | h: 4\n"
          "Node: (8, 4) | f: 9 | g: 6 | h: 3\n"
          "Node: (9, 3) | f: 10 | g: 8 | h: 2\n"
          "Node: (9, 2) | f: 10.5 | g: 9.5 | h: 1\n"
          "Node: (9, 1) | f: 10.5 | g: 10.5 | h: 0\n");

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
    CHECK(weightMatrix[4][15] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (9, 8) | f: 8 | g: 0 | h: 8\n"
          "Node: (8, 7) | f: 7.5 | g: 1.5 | h: 6\n"
          "Node: (7, 6) | f: 7 | g: 3 | h: 4\n"
          "Node: (6, 5) | f: 6.5 | g: 4.5 | h: 2\n"
          "Node: (5, 5) | f: 7 | g: 6 | h: 1\n"
          "Node: (4, 5) | f: 7 | g: 7 | h: 0\n");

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
    CHECK(weightMatrix[1][12] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (4, 8) | f: 7 | g: 0 | h: 7\n"
          "Node: (4, 7) | f: 7 | g: 1 | h: 6\n"
          "Node: (5, 6) | f: 8 | g: 3 | h: 5\n"
          "Node: (6, 5) | f: 8.5 | g: 4.5 | h: 4\n"
          "Node: (7, 4) | f: 9 | g: 6 | h: 3\n"
          "Node: (8, 3) | f: 9.5 | g: 7.5 | h: 2\n"
          "Node: (9, 2) | f: 10 | g: 9 | h: 1\n"
          "Node: (9, 1) | f: 10.5 | g: 10.5 | h: 0\n");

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
    CHECK(weightMatrix[1][12] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (6, 3) | f: 10 | g: 0 | h: 10\n"
          "Node: (5, 3) | f: 10 | g: 1 | h: 9\n"
          "Node: (4, 3) | f: 10 | g: 2 | h: 8\n"
          "Node: (3, 4) | f: 10 | g: 4 | h: 6\n"
          "Node: (2, 5) | f: 9.5 | g: 5.5 | h: 4\n"
          "Node: (2, 6) | f: 10 | g: 7 | h: 3\n"
          "Node: (1, 7) | f: 10 | g: 9 | h: 1\n"
          "Node: (0, 7) | f: 10.5 | g: 10.5 | h: 0\n");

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
    CHECK(weightMatrix[4][13] == 1.5); // 8 huong: canh cheo = 1.5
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
          "Node: (5, 1) | f: 8 | g: 0 | h: 8\n"
          "Node: (6, 2) | f: 8.5 | g: 1.5 | h: 7\n"
          "Node: (6, 3) | f: 9 | g: 3 | h: 6\n"
          "Node: (5, 4) | f: 10 | g: 5 | h: 5\n"
          "Node: (4, 5) | f: 10.5 | g: 6.5 | h: 4\n"
          "Node: (4, 6) | f: 11 | g: 8 | h: 3\n"
          "Node: (4, 7) | f: 11 | g: 9 | h: 2\n"
          "Node: (4, 8) | f: 11 | g: 10 | h: 1\n"
          "Node: (4, 9) | f: 11 | g: 11 | h: 0\n");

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
    CHECK(weightMatrix[0][11] == 1.5); // 8 huong: canh cheo = 1.5
    CHECK(weightMatrix[99][98] == 1);
    CHECK(weightMatrix[0][2] == 0);

    freePath(path);
}

TEST_CASE("task5_test_016")
{
    // O loai 2 (via/vung han che) ton 2.0, cheo vao o loai 2 ton 3.0
    // Chi phi tinh theo o DICH: di thang qua (1,0) = 2 (vao o 2) + 1 (ra o 0) = 3
    // re hon duong vong cheo qua (1,1) = 1.5 + 1.5 + 0.5 (be) = 3.5
    const int m = 3, n = 3;
    int pcbGrid[100][100] = {
        {0, 0, 0}, // 0
        {2, 0, 0}, // 1
        {0, 0, 0}  // 2
    };
    double weightMatrix[100][100];

    PathNode *path = findPCBPath(pcbGrid, m, n, 0, 0, 2, 0, weightMatrix, 1);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0, 0) | f: 2 | g: 0 | h: 2\n"
          "Node: (1, 0) | f: 3 | g: 2 | h: 1\n"
          "Node: (2, 0) | f: 3 | g: 3 | h: 0\n");

    CHECK(weightMatrix[0][3] == 2);   // thang vao o loai 2
    CHECK(weightMatrix[4][3] == 2);   // thang vao o loai 2
    CHECK(weightMatrix[1][3] == 3);   // cheo vao o loai 2: 2 * 1.5
    CHECK(weightMatrix[3][0] == 1);   // tu o loai 2 ra o thuong
    CHECK(weightMatrix[3][4] == 1);
    CHECK(weightMatrix[0][4] == 1.5); // cheo o thuong

    freePath(path);
}

TEST_CASE("task5_test_017")
{
    // Task 5 khong ap dung luat cam cat goc: (0,0) -> (1,1) di cheo du hai o ke la vat can
    const int m = 2, n = 2;
    int pcbGrid[100][100] = {
        {0, 1},
        {1, 0}
    };
    double weightMatrix[100][100];

    PathNode *path = findPCBPath(pcbGrid, m, n, 0, 0, 1, 1, weightMatrix, 1);
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    printPath(path);
    std::cout.rdbuf(oldCout);

    CHECK(buffer.str() ==
          "Solution Path:\n"
          "Node: (0, 0) | f: 2 | g: 0 | h: 2\n"
          "Node: (1, 1) | f: 1.5 | g: 1.5 | h: 0\n");

    int edges = 0;
    double total = 0;
    for (int i = 0; i < m * n; ++i)
        for (int j = 0; j < m * n; ++j)
            if (weightMatrix[i][j] > 0)
            {
                edges++;
                total += weightMatrix[i][j];
            }
    CHECK(edges == 2);
    CHECK(total == doctest::Approx(3.0));
    CHECK(weightMatrix[0][3] == 1.5);
    CHECK(weightMatrix[3][0] == 1.5);
    CHECK(weightMatrix[0][1] == 0); // khong di vao vat can
    CHECK(weightMatrix[1][2] == 0); // vat can khong co canh ra

    freePath(path);
}

TEST_CASE("task5_test_018")
{
    // Exit nam tren vat can -> nullptr, nhung van xay ma tran trong so
    const int m = 2, n = 3;
    int pcbGrid[100][100] = {
        {0, 0, 0},
        {0, 0, 1}
    };
    double weightMatrix[100][100];

    PathNode *path = findPCBPath(pcbGrid, m, n, 0, 0, 1, 2, weightMatrix, 2);
    CHECK(path == nullptr);
    CHECK(weightMatrix[0][1] == 1);
    CHECK(weightMatrix[0][4] == 1.5);
    CHECK(weightMatrix[1][5] == 0);
    CHECK(weightMatrix[2][5] == 0);
}

TEST_SUITE_END();
