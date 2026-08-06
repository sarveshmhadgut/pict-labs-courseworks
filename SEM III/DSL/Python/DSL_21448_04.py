class SearchAlgorithms:
    class_list = []

    def __init__(self, list1):
        self.class_list = list1
        self.class_list.sort()

    def sequential_search(self, elem1):
        """performs sequential search"""
        for i in range(len(self.class_list)):
            if self.class_list[i] == elem1:
                return i

        return None

    def sentinel_search(self, elem2):
        """performs sentinel search"""
        i = 0
        self.class_list.append(elem2)

        while self.class_list[i] != elem2:
            i += 1

        self.class_list.remove(elem2)
        if i == len(self.class_list):
            return None
        else:
            return i

    def binary_search(self, elem3):
        """performs binary search"""
        low = 0
        high = len(self.class_list)
        flag3 = True
        try:
            i = 1
            print("\nInitial values:", i)
            print("low =", low)
            print("high =", high)
            mid = 0
            while low <= high:
                temp = mid
                mid = (low + high) // 2
                if temp == mid:
                    print(
                        "Successfully iterated through list, no matching element found!"
                    )
                    return None
                if self.class_list[mid] == elem3:
                    print(self.class_list[mid], elem3)
                    print("\nBefore iteration:", i)
                    print("low =", low)
                    print("mid =", mid, "(Index of search key)")
                    print("high =", high)
                    return mid

                elif self.class_list[mid] > elem3:
                    high = mid - 1

                else:
                    low = mid + 1
                print("After iteration:", i)
                print("low =", low)
                print("mid =", mid)
                print("high =", high, "\n")
                i += 1

        except IndexError:
            print("\nSuccessfully iterated through list, no matching element found!")
            return None

    def fibonacci_search(self, elem4):
        """performs fibonacci search"""
        fib2 = 0
        fib1 = 1
        fib = 1
        n = len(self.class_list)
        try:
            while fib < n:
                fib2 = fib1
                fib1 = fib
                fib = fib1 + fib2

            i = 0
            offset = 0

            while i < n - 1:
                i = min(offset + fib2, n)
                if self.class_list[i] > elem4:
                    fib = fib2
                    fib1 = fib1 - fib2
                    fib2 = fib - fib1

                elif self.class_list[i] < elem4:
                    offset = i
                    fib = fib1
                    fib1 = fib2
                    fib2 = fib - fib1

                else:
                    return i

        except IndexError:
            print("\nSuccessfully iterated through list, no matching element found!")
            return None


user_list = []
flag = True
while flag:
    user_inp = input("\nEnter roll no of the student: ")

    try:
        int(user_inp)
        flag1 = True

    except ValueError:
        print("Enter valid input!")
        flag1 = False

    if flag1:
        if user_inp in user_list:
            print("\nStudent's roll.no already entered! Re-enter new roll.no below: .")

        else:
            user_list.append(int(user_inp))
            while True:
                condt = input(
                    "Do you want to add more students? ('1' if YES / '0' if NO)"
                )

                if int(condt) == 0:
                    flag = False
                    break

                elif int(condt) == 1:
                    break

                else:
                    print("Enter valid input!")

operation = True
while operation:
    print(
        "\nOperation\t\t-Symbol\nDisplay List\t\t-'d'\nSequential Search\t-'seq'\nSentinel Search\t\t-'sen'\nBinary Search\t\t-'b'\nFibonacci Search\t-'f\nExit\t\t\t-'e'\n"
    )
    opern = input("Enter the symbol of your operation: ")
    if opern.lower() == "d":
        obj = SearchAlgorithms(user_list)
        print(obj.class_list)

    elif opern.lower() == "seq":
        while True:
            a = input("Enter the roll.no to search in training database: ")
            try:
                int(a)
                break

            except ValueError:
                print("Enter valid input!")

        obj1 = SearchAlgorithms(user_list)
        ans1 = obj1.sequential_search(int(a))
        if ans1 == None:
            print("Student didn't attend training program.")

        else:
            print("Student attended training program.")

    elif opern.lower() == "sen":
        while True:
            b = input("Enter the roll.no to search in training database: ")
            try:
                int(b)
                break

            except ValueError:
                print("Enter valid input!")

        obj2 = SearchAlgorithms(user_list)
        ans2 = obj2.sentinel_search(int(b))
        if ans2 == None:
            print("Student didn't attend training program.")

        else:
            print("Student attended training program.")

    elif opern.lower() == "b":
        while True:
            c = input("Enter the roll.no to search in training database: ")
            try:
                int(c)
                break

            except ValueError:
                print("Enter valid input!")

        obj3 = SearchAlgorithms(user_list)
        ans3 = obj3.binary_search(int(c))
        if ans3 == None:
            print("Student didn't attend training program.")

        else:
            print("Student attended training program.")

    elif opern.lower() == "f":
        while True:
            d = input("Enter the roll.no to search in training database: ")
            try:
                int(d)
                break

            except ValueError:
                print("Enter valid input!")

        obj4 = SearchAlgorithms(user_list)
        ans4 = obj4.fibonacci_search(int(d))
        if ans4 == None:
            print("Student didn't attend training program.")

        else:
            print("Student attended training program.")

    elif opern.lower() == "e":
        print("Exit operation executed successfully!")
        operation = False
    else:
        print("Enter valid input!")
