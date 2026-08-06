condt1 = condt2 = condt3 = 0  # initialize conditions to 0.
case1 = case2 = case3 = 0
flag1 = flag2 = flag3 = 1
A = []
B = []
C = []
D = []

class1 = input("Enter the number of students in class: ")

condt1 = input(
    "Do you want to add names of students playing cricket? '1' for YES '0' for NO: "
)
condt2 = input(
    "\nDo you want to add names of students playing badminton? '1' for YES '0' for NO: "
)
condt3 = input(
    "\nDo you want to add names of students playing football? '1' for YES '0' for NO: "
)

try:
    int(class1)
    int(condt1)
    int(condt2)
    int(condt3)
    case1 = 1

except ValueError:
    case1 = 0

n = 1
if case1 == 1:
    while n <= int(class1):
        print("Enter the name of ", n, "(th/st/nd/rd) student")
        stud = input()
        D.append(stud)
        n += 1

    if int(condt1) == 1:
        num1 = int(input("Enter number of cricket players: "))

        if num1 > int(class1):
            print("No.of cricket players cannot exceed total no.of students.")

        else:
            i = 1
            while i <= num1:
                print("\nEnter the name of", i, "(th/st/nd/rd) cricket player.")
                a = input()
                if a not in D:
                    print("Entered student not in class.")

                elif a in A:
                    print("Student name already entered.")

                else:
                    A.append(a)
                    i += 1

    if int(condt2) == 1:
        num2 = int(input("Enter number of badminton players: "))

        if num2 > int(class1):
            print("No.of badminton players cannot exceed total no.of students.")

        else:
            j = 1
            while j <= num2:
                print("\nEnter the name of", j, "(th/st/nd/rd) badminton player.")
                b = input()
                if b not in D:
                    print("Entered student not in class.")

                elif b in B:
                    print("Student name already entered.")

                else:
                    B.append(b)
                    j += 1

    if int(condt3) == 1:
        num3 = int(input("Enter number of football players: "))

        if num3 > int(class1):
            print("No.of football players cannot exceed total no.of students.")

        else:
            k = 1
            while k <= num3:
                print("\nEnter the name of", k, "(th/st/nd/rd) football player.")
                c = input()
                if c not in D:
                    print("Entered student not in class.")

                elif c in C:
                    print("Student name already entered.")

                else:
                    C.append(c)
                    k += 1

    print("\nList of students in class", D)
    print("\nList of cricket players: ", A)
    print("\nList of badminton players: ", B)
    print("\nList of football players: ", C)

    def union(list1, list2):
        """performs union operation on two lists."""

        i1 = 0
        uni = []

        while i1 < len(list1):
            uni.append(list1[i1])
            i1 += 1

        i1 = 0
        while i1 < len(list2):
            uni.append(list2[i1])
            i1 += 1

        i1 = 0
        while i1 < len(list1):
            j1 = 0
            while j1 < len(list2):
                if list1[i1] == list2[j1]:
                    uni.remove(list1[i1])

                j1 += 1
            i1 += 1

        return uni

    def intersection(list3, list4):
        """performs intersection operation on two lists."""

        intn = []
        i2 = 0

        while i2 < len(list3):
            j2 = 0
            while j2 < len(list4):
                if list3[i2] == list4[j2]:
                    intn.append(list3[i2])
                j2 += 1

            i2 += 1

        return intn

    def difference(list5, list6):
        """performs difference operation on two lists."""
        diff = []
        i3 = 0

        while i3 < len(list5):
            diff.append(list5[i3])
            i3 += 1

        i3 = 0
        while i3 < len(list5):
            j3 = 0
            while j3 < len(list6):
                if list5[i3] == list6[j3]:
                    diff.remove(list5[i3])

                j3 += 1

            i3 += 1

        return diff

    opn1 = input(
        "\nDo you want to find students playing cricket & badminton. ('1' for YES/ '0' for NO): "
    )

    opn2 = input(
        "\nDo you want to find students playing either cricket or badminton only. ('1' for YES/ '0' for NO): "
    )

    opn3 = input(
        "\nDo you want to find students playing neither cricket nor badminton. ('1' for YES/ '0' for NO): "
    )

    opn4 = input(
        "\nDo you want to find students playing cricket and football but not badminton. ('1' for YES/ '0' for NO: "
    )

    try:
        int(opn1)
        int(opn2)
        int(opn3)
        int(opn4)
        case2 = 1

    except ValueError:
        case2 = 0

    if case2 == 1:
        if int(opn1) == 1:
            cb = intersection(A, B)
            print("List of students playing cricket & badminton: ", cb)

        if int(opn2) == 1:
            cbo = difference(union(A, B), intersection(A, B))
            print("List of students playing either cricket or badminton: ", cbo)

        if int(opn3) == 1:
            ncb = difference(D, union(A, B))
            print("No.of students playing neither cricket not badminton: ", len(ncb))

        if int(opn4) == 1:
            cfo = difference(union(A, C), B)
            print(
                "No.of students playing cricket and football but not badminton: ",
                len(cfo),
            )

    if case2 == 0:
        print("Enter valid input.")

if case1 == 0:
    print("Enter valid input")
