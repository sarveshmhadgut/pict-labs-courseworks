class Strings:
    class_string = ""
    string_list = []

    def __init__(self, string1):
        self.class_string = string1

    def length_of_string(self, string1):
        """finds length of a string."""

        i = 0
        try:
            while True:
                string1[i]
                i += 1

        except IndexError:
            return i

    def list_of_strings(self):
        """creates list of substrings."""

        p1 = 0
        p2 = 0
        s = ""
        len2 = self.length_of_string(self.class_string)

        while p2 < len2:
            if self.class_string[p2] != " ":
                s += self.class_string[p2]
                p2 += 1

            else:
                self.string_list.append(s)
                s = ""
                p2 += 1
                p1 = p2

        s = ""
        while p1 < len2:
            s += self.class_string[p1]
            p1 += 1

        self.string_list.append(s)

    def longest_string(self):
        """returns list of longest substrings."""

        length = 0
        long_list = []
        i = 0
        self.list_of_strings()
        l = len(self.string_list)

        while i < l:
            var3 = self.string_list[i]
            len3 = self.length_of_string(var3)

            if len3 == length and var3 not in long_list:
                long_list.append(var3)

            elif len3 > length:
                long_list = []
                long_list.append(var3)
                length = len3
            i += 1

        return long_list

    def index_list_of_substring(self, word):
        """return list of indexes of substring."""
        m = self.length_of_string(self.class_string)
        n = self.length_of_string(word)
        i = 0
        ind_lst = []
        while i < m:
            p1 = i
            p2 = 0
            while p2 < n and p1 < m and self.class_string[p1] == word[p2]:
                p2 += 1
                p1 += 1
            if p2 == n:
                ind_lst.append(i)
                i += 1
            else:
                i += 1
        return ind_lst

    def palindrome(self):
        """checks whether the string is a palindrome."""

        i = 0
        l = self.length_of_string(self.class_string)
        if l == 1:
            flag = 1

        else:
            while i <= (l // 2):
                if self.class_string[i] == self.class_string[(l - i - 1)]:
                    flag = 1

                else:
                    flag = 0
                    break

                i += 1

        if flag == 1:
            print("Entered string is a Palindrome.")

        elif flag == 0:
            print("Entered string is not a palindrome.")

    def occurrence_of_words(self):
        """returns dictionary of words & their frequency."""

        word_dict = dict()
        self.list_of_strings()
        words = self.string_list

        for i in words:
            if i in word_dict:
                word_dict[i] += 1
            else:
                word_dict[i] = 1

        return word_dict


input_string = str(input("Enter your string: "))
flag_operations = True
flag = 1

while flag_operations:
    if int(flag) == 1:
        print(
            "\nOperations\t\tSymbols\nlongest word\t\t-'l;\nfrequency of word\t-'f'\ncheck palindrome\t-'p'\nfirst index of app\t-'i'\noccurance of each word\t-'o'\nexit\t\t\t-'e'\n"
        )
        operation = input("Enter your operation symbol: ")

        if operation.lower() == "l":
            class_obj1 = Strings(input_string)
            longest_string = class_obj1.longest_string()
            print("Longest sub-strings in your string is/are:  ")
            for var in longest_string:
                print(var)

        elif operation.lower() == "f":
            char1 = input("Enter the character whose frequency you wanna check: ")
            class_obj2 = Strings(input_string)
            freq_list = class_obj2.index_list_of_substring(char1)
            freq = 0
            for var in freq_list:
                freq += 1

            print(
                "Your entered character is '", char1, "' and it's frequency is: ", freq
            )

        elif operation.lower() == "p":
            class_obj3 = Strings(input_string)
            class_obj3.palindrome()

        elif operation.lower() == "i":
            word1 = input("The word whose first index of appearance you wanna find: ")
            class_obj4 = Strings(input_string)
            index_lst = class_obj4.index_list_of_substring(word1)

            print(
                "Your entered word is '",
                word1,
                "' & its index of 1st appearance is: ",
                index_lst[0],
            )

        elif operation.lower() == "o":
            class_obj5 = Strings(input_string)
            word_dict1 = class_obj5.occurrence_of_words()
            print(" Word\tFrequency")
            for key, value in word_dict1.items():
                print("\n", key, "\t", value)

        elif operation.lower() == "e":
            print("\nExit operation executed successfully!")
            flag_operations = False

        else:
            print("Enter valid input.")

        flag = input(
            "\nDo you want to perform operations on string again? '1' for YES / '0' for NO: "
        )

    elif int(flag) == 0:
        flag = 0
        flag_operations = False
        print("\nExit operation executed successfully!")

    else:
        print("Enter valid input.")
