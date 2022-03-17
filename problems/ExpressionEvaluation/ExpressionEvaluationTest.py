import unittest

from ExpressionEvaluation import evaluate


class TestEvaluate(unittest.TestCase):

    def test_valid_expressions(self):
        test_cases = [
            ("((3 * 10) - 4) + (78 / (2 - 1))", 104.0),
            ("13 + (42 - 12) * 3", 103.0),
            ("2 ** 3 * 4", 32.0),
            ("2 ** 3 ** 2", 512),  # ** is right-associative
            ("(2 ** 3) ** 2", 64),
            ("10 / 2 + 8", 13.0),
            ("10 - 4 - 3", 3),  # - is left-associative
            ("0 / 5", 0.0),
            ("2 * 0 + 8", 8.0),
            ("(4 - 8) / 6", -2/3),
            ("(((5 + 2) * 3) - 10 ) / 2", 5.5),
            ("3 * (5-2)", 9.0),
            ("   98/   7 ", 14.0),
        ]
        for expression, expected_result in test_cases:
            with self.subTest(expression=expression):
                self.assertEqual(evaluate(expression), expected_result)

    def test_invalid_expressions(self):
        test_cases = [
            "13 + (42 - 12 * 3",
            "-5 * 10 + 2",
            "8 / 2)",
            "(1 + 2))",
            "8/ (3 - 3)) ",
            "1 / 0",
            "5 * (6 + 3",
            "5 + * 10",
            "abc / 2",
            "5 % 3",
            "4 & 8",
            "",
        ]
        for expression in test_cases:
            with self.subTest(expression=expression):
                self.assertIsNone(evaluate(expression))


if __name__ == '__main__':
    unittest.main()
