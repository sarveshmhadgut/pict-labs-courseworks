class Matrix:
    classMatrix = []

    def __init__(self, m, n):
        matrix = []
        """constructor to add elements to matrix"""

        for j in range(0, int(m)):
            matrixR = []
            for i in range(0, int(n)):
                print(
                    "Enter your element at the postion [",
                    i,
                    " , ",
                    j,
                    "]: ",
                )
                elem = input()
                matrixR.append(int(elem))

            matrix.append(matrixR)

        self.classMatrix = matrix

    def Display(self, matrixD):
        for i in range(len(matrixD)):
            print(matrixD[i])

    def matrix_addition(self, obj1):
        """returns matrix addition"""

        addMatrix = []

        if len(self.classMatrix[0]) == len(obj1[0]) and len(self.classMatrix) == len(
            obj1
        ):
            for i in range(len(self.classMatrix)):
                mRow = []
                for j in range(len(self.classMatrix[i])):
                    mat_add = self.classMatrix[i][j] + obj1[i][j]
                    mRow.append(mat_add)

                addMatrix.append(mRow)

        return addMatrix

    def matrix_subtraction(self, obj2):
        """returns matrix subtraction"""

        subMatrix = []

        if len(self.classMatrix[0]) == len(obj2[0]) and len(self.classMatrix) == len(
            obj2
        ):
            for i in range(len(self.classMatrix)):
                mRow = []

                for j in range(len(self.classMatrix[i])):
                    mat_sub = self.classMatrix[i][j] - obj2[i][j]
                    mRow.append(mat_sub)

                subMatrix.append(mRow)

        return subMatrix

    def matrix_multiplication(self, obj3):
        """returns matrix multiplication"""

        multi_matrix = []

        if len(self.classMatrix[0]) == len(obj3):
            for i in range(len(self.classMatrix)):
                multiR = []
                for j in range(len(obj3[0])):
                    multiR.append(0)

                multi_matrix.append(multiR)

            for i in range(len(self.classMatrix)):
                for j in range(len(obj3[0])):
                    elem = 0
                    for k in range(len(self.classMatrix[0])):
                        elem += self.classMatrix[i][k] * obj3[k][j]
                    multi_matrix[i][j] = elem

        return multi_matrix

    def matrix_transpose(self):
        """returns matrix transpose."""

        transposeMatrix = []

        for i in range(len(self.classMatrix[0])):
            transposeR = []
            for j in range(len(self.classMatrix)):
                transposeR.append(0)

            transposeMatrix.append(transposeR)

        i = 0
        j = 0
        for i in range(len(transposeMatrix)):
            for j in range(len(transposeMatrix[i])):
                transposeMatrix[i][j] = self.classMatrix[j][i]

        return transposeMatrix


flag = True

while flag:
    mat_row1 = input("Enter no.of rows of matrix A: ")
    mat_column1 = input("Enter no.of column of matrix B: ")

    try:
        int(mat_row1)
        int(mat_column1)
        flag = False

    except ValueError:
        print("Enter valid input.")
        flag = True


flag = True

while flag:
    mat_row2 = input("\nEnter no.of rows of matrix B: ")
    mat_column2 = input("Enter no.of column of matrix B: ")

    try:
        int(mat_row2)
        int(mat_column2)
        flag = False

    except ValueError:
        print("Enter valid input.")
        flag = True

print("\nEnter elements of matrix A:")
user_matrix1 = Matrix(int(mat_row1), int(mat_column1))

print("\nEnter elements of matrix B:")
user_matrix2 = Matrix(int(mat_row2), int(mat_column2))

flagE = 1

operations = True
while operations:
    if int(flagE) == 1:
        print(
            "\nOperations\tSymbols\nDisplay\t\t- 'd'\nTranspose\t- 't'\nAddition\t- 'a'\nSubtraction\t- 's'\nMultiplication\t- 'm'\nExit\t\t- 'e'"
        )

        option = input("Enter symbol of your operation: ")
        if option.lower() == "d":
            disp = input(
                "Which matrix/matrices do you wanna display?'1' for A / '2' for B / '12' for both: "
            )

            if int(disp) == 1:
                print("\nYour matrix A is: ")
                user_matrix1.Display(user_matrix1.classMatrix)

            elif int(disp) == 2:
                print("\nYour matrix B is: ")
                user_matrix2.Display(user_matrix2.classMatrix)

            elif int(disp) == 12:
                print("\nYour matrix A is: ")
                user_matrix1.Display(user_matrix1.classMatrix)

                print("\nYour matrix B is: ")
                user_matrix2.Display(user_matrix2.classMatrix)

            else:
                print("\nInvalid input!")

        elif option.lower() == "a":
            add = user_matrix1.matrix_addition(user_matrix2.classMatrix)
            if add:
                print("\nmatrix A + matrix B is:\n")
                user_matrix1.Display(add)

            else:
                print("\nCannot perform matrix addition.(rows != columns)")

        elif option.lower() == "s":
            opn = input(
                "Enter '12' to perform A - B or '21' to perform B - A: ")
            if int(opn) == 12:
                sub12 = user_matrix1.matrix_subtraction(
                    user_matrix2.classMatrix)
                if sub12:
                    print("\nmatrix A - martix B is:\n ")
                    user_matrix1.Display(sub12)

                else:
                    print("\nCannot perform matrix subtraction.(rows != columns)")

            elif int(opn) == 21:
                sub21 = user_matrix2.matrix_subtraction(
                    user_matrix1.classMatrix)
                if sub21:
                    print("matrix B - martix A is:\n ")
                    user_matrix1.Display(sub21)

                else:
                    print("\nCannot perform matrix subtraction.(rows != columns)")

            else:
                print("\nInvalid input!")

        elif option.lower() == "t":
            disp2 = input(
                "\nOn which matrix/matrices do you wanna perform transpose operation?'1' (A)T or '2' for (B)T or '12' for both: "
            )

            if int(disp2) == 1:
                tPose1 = user_matrix1.matrix_transpose()
                print("\nTranspose of your matrix A is: ")
                user_matrix1.Display(tPose1)

            elif int(disp2) == 2:
                tPose2 = user_matrix2.matrix_transpose()
                print("\nTranspose of your matrix B is: ")
                user_matrix1.Display(tPose2)

            elif int(disp2) == 12:
                tPose1 = user_matrix1.matrix_transpose()
                tPose2 = user_matrix2.matrix_transpose()
                print("\nTranspose of your matrix A is: ")
                user_matrix1.Display(tPose1)

                print("\nTranspose of your matrix B is: ")
                user_matrix1.Display(tPose2)
            else:
                print("\nInvalid input!")

        elif option.lower() == "m":
            opn = input(
                "\nEnter 'ab' to perform  A * B or 'ba' to perform B * A: ")

            if opn.lower() == "ab":
                multi12 = user_matrix1.matrix_multiplication(
                    user_matrix2.classMatrix)
                if multi12:
                    print("\nmatrix A * matrix B is:\n ")
                    user_matrix1.Display(multi12)

                else:
                    print(
                        "\nCannot perform matrix multiplication.(columns of A != rows of B)"
                    )

            if opn.lower() == "ba":
                multi21 = user_matrix2.matrix_multiplication(
                    user_matrix1.classMatrix)
                if multi21:
                    print("\nmatrix B * matrix A is:\n ")
                    user_matrix1.Display(multi21)

                else:
                    print(
                        "\nCannot perform matrix multiplication.(columns of B != rows of A)"
                    )

            else:
                print("\nInvalid input!")

        elif option.lower() == "e":
            operation = False
            print("\nExit operation executed sucessfully!")

        else:
            print("\nInvalid input!")

        flagE = input(
            "\nDo you want to perform operations on matrices again? '1' for YES / '0' for NO: "
        )

    elif int(flagE) == 0:
        flag = 0
        operations = False
        print("\nExit operation executed sucessfully!")

    else:
        print("\nInvalid input!")
