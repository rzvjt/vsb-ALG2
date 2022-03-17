from operator import add, sub, truediv, mul, pow



class _eval:
    valid = " ()0123456789+-/*"
    numbers = "0123456789"
    operants = {
        '**': pow,
        '*': mul, '/': truediv,
        '+': add, '-': sub
    }


    def _tokenize(expression: str):
        expression = expression.strip() + "+"
        tokens = list()
        def _append_number(number_start: int, idx: int):
            if number_start != -1:
                tokens.append(int(expression[number_start:idx]))
                return -1
            return number_start
        number_start = -1
        for idx, c in enumerate(expression):
            if c not in _eval.valid:
                return None
            if c == ' ':
                number_start = _append_number(number_start, idx)
            elif c in _eval.numbers:
                if number_start == -1:
                    number_start = idx
            else:
                number_start = _append_number(number_start, idx)
                if c == '*' and len(tokens) > 0 and tokens[-1] == '*':
                    tokens[-1] = '**'
                else:
                    tokens.append(c)
        tokens.pop()
        return tokens


    def _build_tree(tokens: list, idx: int, local = True):
        data = list()
        is_operator = False
        while idx < len(tokens) and tokens[idx] != ')':
            if is_operator:
                if tokens[idx] not in _eval.operants:
                    return None, None
                data.append(tokens[idx])
                is_operator = False
            else:
                if tokens[idx] == '(':
                    part, idx = _eval._build_tree(tokens, idx + 1)
                    if part == None:
                        return None, None
                    data.append(part)
                elif isinstance(tokens[idx], int):
                    data.append(tokens[idx])
                else:
                    return None, None
                is_operator = True
            idx += 1
        if len(data) % 2 == 0:
            return None, None
        # Inside parentheses the loop must stop at a ')'; at the top level it must not.
        if local and idx >= len(tokens):
            return None, None
        if not local and idx < len(tokens):
            return None, None
        return data, idx


    def _prec_eval(tree: list, operators: tuple, right_assoc: bool = False):
        # Folds every operator of one precedence level. Right-associative operators
        # (only **) are folded from the right: 2 ** 3 ** 2 == 2 ** (3 ** 2).
        items = tree[::-1] if right_assoc else tree
        operator = None
        result = list()
        is_operator = False
        for value in items:
            if is_operator:
                if value not in operators:
                    result.append(value)
                operator = value
                is_operator = False
            else:
                if operator not in operators:
                    result.append(value)
                elif right_assoc:
                    result[-1] = operator(value, result[-1])
                else:
                    result[-1] = operator(result[-1], value)
                is_operator = True
        return result[::-1] if right_assoc else result


    def _evaluate(tree: list | int):
        if not isinstance(tree, list):
            return tree
        for idx, value in enumerate(tree):
            if isinstance(value, list):
                tree[idx] = _eval._evaluate(value)
            elif value in _eval.operants:
                tree[idx] = _eval.operants[value]
        tree = _eval._prec_eval(tree, (pow,), right_assoc=True)
        tree = _eval._prec_eval(tree, (mul, truediv))
        tree = _eval._prec_eval(tree, (add, sub))
        return tree[0]



def evaluate(expression: str):
    """Evaluates an expression of non-negative integers, + - * / ** and parentheses.
    Returns None for an invalid expression or a division by zero."""
    tokens = _eval._tokenize(expression)
    if tokens is None:
        return None
    tree, _ = _eval._build_tree(tokens, 0, False)
    if tree is None:
        return None
    try:
        return _eval._evaluate(tree)
    except ZeroDivisionError:
        return None
