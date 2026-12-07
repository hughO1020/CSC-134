# M7BONUS - From Struct to Class
Student: Hugh

## AI Prompts Used

1. Help me convert my C++ Hero struct into a class with private data members.

2. Make a constructor that accepts a hero name and maximum HP. A new hero should start with full HP.

3. Add const getters for getName(), getHp(), and getMaxHp().

4. Make takeDamage() prevent HP from going below zero.

5. Make heal() prevent HP from going above maximum HP.

6. Make sure the class rejects invalid hero names and maximum HP values.

7. Create two heroes in main() and test damage past zero, healing past maximum, and a normal HP change.

8. Check the program against the assignment requirements and make sure it compiles with C++17 without warnings.

## Planning

- Convert Hero from a struct into a class.
- Make name, hp, and maxHp private.
- Use a constructor to initialize each hero.
- Use const getters to access private information.
- Keep all HP validation inside the class.
- Test the class using two different heroes.