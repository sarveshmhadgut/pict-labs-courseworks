class QuickSort:
    list_percent = []
    list_rollNo = []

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

    def quickSort(self, listR1, low=0, high=len(list_percent)):
        if low >= high:
            return

        else:
            pivot = high - 1
            i = low
            j = low

            while j < high:
                print("\nPass:", j + 1)
                print("low=", low, ", high=", high, ", pivot=", pivot)

                if listR1[j] < listR1[pivot]:
                    print("Elements", listR1[i], "and", listR1[j], "were swapped.")
                    listR1[i], listR1[j] = listR1[j], listR1[i]
                    print("Updated list:", listR1)
                    i += 1

                j += 1

        print("Elements", listR1[i], "and", listR1[pivot], "were swapped.")
        listR1[i], listR1[pivot] = listR1[pivot], listR1[i]
        print("Updated list:", listR1)

        print("quickSort(listR1,{},{})".format(low, i))
        print("quickSort(listR1,{},{})".format(i + 1, high))
        self.quickSort(listR1, low, i)
        self.quickSort(listR1, i + 1, high)

    def __del__(self):
        print("Exit operation executed sucessfully!")


obj = QuickSort()

operation = True
while operation:
    print("\nOperation\t\t-Symbol\nQuick Sort\t\t'q'\nExit\t\t\t-'e'\n")
    opern = input("Enter the symbol of your operation: ")
    if opern.lower() == "q":
        objList = obj.list_percent
        obj.quickSort(obj.list_percent, 0, len(obj.list_percent))

    elif opern.lower() == "e":
        del obj
        operation = False

    else:
        print("Enter valid input!")
