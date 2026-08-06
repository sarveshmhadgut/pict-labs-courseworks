class Perecentage:
    list_rollNo = []
    list_percent = []

    def __init__(self):
        flag1 = True

        while flag1:
            flag2 = True
            while flag2:
                rollNo = input("Enter the roll.no of the student: ")

                try:
                    int(rollNo)
                    if int(rollNo) in self.list_rollNo:
                        print("\nData of roll no", rollNo, "already entered!")

                    else:
                        if int(rollNo) > 0:
                            self.list_rollNo.append(int(rollNo))
                            flag2 = False

                        else:
                            print("\nRoll.no cannot be -ve.\n")

                except ValueError:
                    print("\nEnter valid input!\n")

            flag3 = True
            while flag3:
                print("Enter the percentage scored by Roll.no", rollNo)
                percent = input()
                try:
                    float(percent)
                    if float(percent) > 0:
                        self.list_percent.append(float(percent))
                        flag3 = False

                    else:
                        print("Percentage cannot be -ve.\n")
                except ValueError:
                    print("Enter valid input!\n")
                    flag3 = True

            flag4 = True
            while flag4:
                condt1 = input(
                    "\nDo you want more student data?('y' if YES / 'n' if NO):"
                )

                if condt1.lower() == "n":
                    flag1 = False
                    flag4 = False

                elif condt1.lower() == "y":
                    flag1 = True
                    flag4 = False

                else:
                    print("Enter valid input!\n")
                    flag4 = True

    def bubbleSort(self):
        listP1 = self.list_percent.copy()
        listR1 = self.list_rollNo.copy()
        for j in range(len(listP1) - 1):
            print("\nPass", j + 1, ":")
            for i in range(len(listP1) - 1):
                if listP1[i] > listP1[i + 1]:
                    listP1[i], listP1[i + 1] = listP1[i + 1], listP1[i]
                    listR1[i], listR1[i + 1] = listR1[i + 1], listR1[i]

                    print(
                        "\tElements", listP1[i], "and", listP1[i + 1], "were swapped."
                    )

            print("\tUpdated list after pass", j + 1, ":", listP1)

        print("\n-" * 7, "Leaderboard", "-" * 7)
        print("Roll.no\t\tPercentage")
        for i in range(1, 6):
            try:
                print(listR1[-i], "\t\t", listP1[-i])

            except IndexError:
                print("\n")
                break

    def bubbleSortOpt(self):
        listP1 = self.list_percent.copy()
        listR1 = self.list_rollNo.copy()

        swapFlag = True
        while swapFlag:
            i = 0
            k = 1
            swapFlag = False
            while i < len(listP1) - 1:
                print("Pass", k, ":")
                if listP1[i] > listP1[i + 1]:
                    listP1[i], listP1[i + 1] = listP1[i + 1], listP1[i]
                    listR1[i], listR1[i + 1] = listR1[i + 1], listR1[i]

                    swapFlag = True
                    print("Elements", listP1[i], "and", listP1[i + 1], "were swapped.")
                print("Updated list:", listP1)
                i += 1
                k += 1

        print("-" * 7, "Leaderboard", "-" * 7)
        print("Roll.no\t\tPercentage")
        for i in range(1, 6):
            try:
                print(listR1[-i], "\t\t", listP1[-i])

            except IndexError:
                print("\n")
                break

    def selectionSort(self):
        listP2 = self.list_percent.copy()
        listR2 = self.list_rollNo.copy()
        flag = True
        while flag:
            for i in range(len(listP2)):
                print("Pass", i + 1)
                temp = listP2[i]
                k = 0
                for j in range(1, len(listP2) - i):
                    if listP2[i + j] < listP2[i] and listP2[i + j] < temp:
                        temp = listP2[i + j]
                        k = j

                if k != 0:
                    print("Element", listP2[i], "and", listP2[i + k], "were swapped.")
                    listP2[i], listP2[i + k] = listP2[i + k], listP2[i]
                    listR2[i], listR2[i + k] = listR2[i + k], listR2[i]

                else:
                    flag = False
                print("Updated list:", listP2, "\n")

        print("-" * 7, "Leaderboard", "-" * 7)
        print("Roll.no\t\tPercentage")
        for i in range(1, 6):
            try:
                print(listR2[-i], "\t\t", listP2[-i])

            except IndexError:
                print("\n")
                break

    def insertionSort(self):
        listP3 = self.list_percent.copy()
        listR3 = self.list_rollNo.copy()
        for i in range(1, len(listP3)):
            print("Pass", i)
            flagI = True
            while flagI:
                for j in range(i + 1):
                    if listP3[i - j] < listP3[i - j - 1] and i - j > 0:
                        listP3[i - j], listP3[i - j - 1] = (
                            listP3[i - j - 1],
                            listP3[i - j],
                        )
                        listR3[i - j], listR3[i - j - 1] = (
                            listR3[i - j - 1],
                            listR3[i - j],
                        )

                        print(
                            "Element",
                            listP3[i - j],
                            "and",
                            listP3[i - j - 1],
                            "were swapped.",
                        )
                        flagI = True

                    else:
                        flagI = False
        print("-" * 7, "Leaderboard", "-" * 7)
        print("Roll.no\t\tPercentage")
        for i in range(1, 6):
            try:
                print(listR3[-i], "\t\t", listP3[-i])

            except IndexError:
                print("\n")
                break

    def shellSort(self):
        listP4 = self.list_percent.copy()
        gap = len(listP4) // 2
        k = 1

        while gap > 0:
            print("\nPass :", k, "\n\tGap = ", gap)

            i = gap
            while i < len(listP4):
                j = i - gap
                while i >= 0:
                    if listP4[j + gap] < listP4[j]:
                        listP4[j + gap], listP4[j] = listP4[j], listP4[j + gap]
                        print(
                            "\tElement",
                            listP4[j + gap],
                            "and",
                            listP4[j],
                            "were swapped.",
                        )
                        print("\tUpdated list:", listP4, "\n")

                    else:
                        break

                    j = j - gap
                i += 1
            print("\tUpdated list after pass", k, ":", listP4)
            k += 1
            gap = gap // 2

    def __del__(self):
        print("Exit operation executed sucessfully!")


obj = Perecentage()

operation = True
while operation:
    print(
        "\nOperation\t\t-Symbol\nBubble Sorting\t\t-'b'\nSelection Sort\t\t-'sel'\nInsertion Sort\t\t-'i'\nShell Sort\t\t-'sh'\nExit\t\t\t-'e'\n"
    )
    opern = input("Enter the symbol of your operation: ")
    if opern.lower() == "b":
        obj.bubbleSortOpt()

    elif opern.lower() == "sel":
        obj.selectionSort()

    elif opern.lower() == "i":
        obj.insertionSort()

    elif opern.lower() == "sh":
        obj.shellSort()

    elif opern.lower() == "e":
        operation = False
        del obj

    else:
        print("Enter valid input!")
