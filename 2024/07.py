input_path = "inputs/07.txt"
with open(input_path) as input_file:
    answers = []
    equations = []
    for line in input_file:
        answer, numbers = line.split(": ")
        answers.append(int(answer))
        equations.append([int(i) for i in numbers.split()])

# Part 1
def can_be_true(answer, equation):
    if len(equation) == 2:
        if sum(equation) == answer:
            return True
        return equation[0] * equation[1] == answer
    plus_equation = [sum(equation[:2])] + equation[2:]
    if can_be_true(answer, plus_equation):
        return True
    mult_equation = [equation[0] * equation[1]] + equation[2:]
    if can_be_true(answer, mult_equation):
        return True

sum_true_equations = 0
for i, answer in enumerate(answers):
    if can_be_true(answer, equations[i]):
        sum_true_equations += answer
print(sum_true_equations)


# Part 2
def can_be_true2(answer, equation):
    if len(equation) == 2:
        if sum(equation) == answer:
            return True
        if int(str(equation[0]) + str(equation[1])) == answer:
            return True
        return equation[0] * equation[1] == answer

    if sum(equation) > answer:
        return False

    plus_equation = [sum(equation[:2])] + equation[2:]
    if can_be_true2(answer, plus_equation):
        return True
    mult_equation = [equation[0] * equation[1]] + equation[2:]
    if can_be_true2(answer, mult_equation):
        return True
    concat_equation = [int(str(equation[0]) + str(equation[1]))] + equation[2:]
    if can_be_true2(answer, concat_equation):
        return True

sum_true_equations2 = 0
for i, answer in enumerate(answers):
    if can_be_true2(answer, equations[i]):
        sum_true_equations2 += answer
print(sum_true_equations2)



