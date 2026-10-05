#include "StandardIncludes.h"

static void AddVectors()
{
    glm::vec2 a = { 3, 5 };
    glm::vec2 b = { 2, -1 };

    glm::vec2 c = a + b;

    cout << glm::to_string(c) << endl;

    glm::vec3 d = { 3, 5, 1 };
    glm::vec3 e = { 2, -1, -1 };

    glm::vec3 f = d + e;

    cout << glm::to_string(f) << endl;
}

static glm::vec3 pos = { 2, 2, 2 };

static void MultiplyVectors()
{
    glm::vec3 dest = { 1, 0, 0 };

    glm::vec3 dir = dest - pos;

    dir = glm::normalize(dir);

    pos += (dir * 0.1f);

    cout << glm::to_string(pos) << endl;
}

static void Distance()
{
    glm::vec3 p1 = { 1, 1, 0 };
    glm::vec3 p2 = { 2, 1, 2 };

    float distance = glm::distance(p1, p2);

    cout << "Distance = " << distance << endl;
}

static void DotProduct()
{
    glm::vec3 source = { 0, 0, 0 };

    glm::vec3 a = { 0, 2, 0 };
    glm::vec3 b = { 1, 1, 0 };

    glm::vec3 aVec = a - source;
    glm::vec3 bVec = b - source;

    aVec = glm::normalize(aVec);
    bVec = glm::normalize(bVec);

    float dot = glm::dot(aVec, bVec);

    cout << "Dot = " << dot << endl;
}

static void CrossProduct()
{
    glm::vec3 source = { 0, 0, 0 };

    glm::vec3 a = { 0, 2, 0 };
    glm::vec3 b = { 1, 1, 0 };

    glm::vec3 aVec = a - source;
    glm::vec3 bVec = b - source;

    glm::vec3 cross = glm::cross(aVec, bVec);

    cross = glm::normalize(cross);

    cout << "Cross = " << glm::to_string(cross) << endl;
}

static void IdentityMatrix()
{
    glm::mat4 matrix = glm::mat4(1.0f);

    cout << glm::to_string(matrix) << endl;
}

static void MatrixOperations()
{
    glm::mat4 matrix1 =
    {
        { 1, 1, 1, 1 },
        { 2, 2, 2, 2 },
        { 3, 3, 3, 3 },
        { 4, 4, 4, 4 }
    };

    glm::mat4 matrix2 =
    {
        { 5, 5, 5, 5 },
        { 6, 6, 6, 6 },
        { 7, 7, 7, 7 },
        { 8, 8, 8, 8 }
    };

    cout << "Matrix1: " << glm::to_string(matrix1) << endl;
    cout << "Matrix2: " << glm::to_string(matrix2) << endl;
    cout << "Add M1 to M2: " << glm::to_string(matrix1 + matrix2) << endl;
    cout << "Subtract M2 from M1: " << glm::to_string(matrix1 - matrix2) << endl;
    cout << "Multiply M1 and M2: " << glm::to_string(matrix1 * matrix2) << endl;
    cout << "Multiply M2 and M1: " << glm::to_string(matrix2 * matrix1) << endl;
}

static void IdentityMultiplication()
{
    glm::mat4 matrix1 = glm::mat4(1.0f);

    glm::mat4 matrix2 =
    {
        { 5, 5, 5, 5 },
        { 6, 6, 6, 6 },
        { 7, 7, 7, 7 },
        { 8, 8, 8, 8 }
    };

    cout << "Matrix1: " << glm::to_string(matrix1) << endl;
    cout << "Matrix2: " << glm::to_string(matrix2) << endl;
    cout << "Multiply M1 and M2: " << glm::to_string(matrix1 * matrix2) << endl;
    cout << "Multiply M2 and M1: " << glm::to_string(matrix2 * matrix1) << endl;
}

static void Translation()
{
    glm::mat4 matrix1 = glm::mat4(1.0f);

    glm::vec3 pos1 = { 0, 0, 0 };

    matrix1 = glm::translate(matrix1, pos1);

    cout << "Translation Matrix 1: " << glm::to_string(matrix1) << endl;

    glm::mat4 matrix2 = glm::mat4(1.0f);

    glm::vec3 pos2 = { 1, 2, 3 };

    matrix2 = glm::translate(matrix2, pos2);

    cout << "Translation Matrix 2: " << glm::to_string(matrix2) << endl;
}

static void Scale()
{
    glm::mat4 matrix = glm::mat4(1.0f);

    glm::vec3 objectScale = { 2, 2, 2 };

    matrix = glm::scale(matrix, objectScale);

    cout << "Scale Matrix: " << glm::to_string(matrix) << endl;
}

static void Rotate()
{
    glm::mat4 matrix = glm::mat4(1.0f);

    float angle = 0.1f;

    glm::vec3 objectRotate = { 0, 1, 0 };

    matrix = glm::rotate(matrix, angle, objectRotate);

    cout << "Rotation Matrix: " << glm::to_string(matrix) << endl;
}

int main(void)
{
    cout << "===== VECTOR ADDITION =====" << endl;
    AddVectors();

    cout << endl;
    cout << "===== VECTOR MOVEMENT =====" << endl;

    for (int count = 0; count < 10; count++)
    {
        MultiplyVectors();
    }

    cout << endl;
    cout << "===== DISTANCE =====" << endl;
    Distance();

    cout << endl;
    cout << "===== DOT PRODUCT =====" << endl;
    DotProduct();

    cout << endl;
    cout << "===== CROSS PRODUCT =====" << endl;
    CrossProduct();

    cout << endl;
    cout << "===== IDENTITY MATRIX =====" << endl;
    IdentityMatrix();

    cout << endl;
    cout << "===== MATRIX OPERATIONS =====" << endl;
    MatrixOperations();

    cout << endl;
    cout << "===== IDENTITY MULTIPLICATION =====" << endl;
    IdentityMultiplication();

    cout << endl;
    cout << "===== TRANSLATION =====" << endl;
    Translation();

    cout << endl;
    cout << "===== SCALE =====" << endl;
    Scale();

    cout << endl;
    cout << "===== ROTATION =====" << endl;
    Rotate();

    cout << endl;
    cout << "Press Enter to exit...";

    cin.get();

    return 0;
}