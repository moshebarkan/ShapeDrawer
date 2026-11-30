import re
import sys
import subprocess
import logging
from enum import Enum
from typing import List

# Configure logging to write only to a file
test_log_file = "ex5.log"

# Configure root logger to write to file
logging.basicConfig(
    filename=test_log_file,
    filemode="w",
    level=logging.INFO,
    format="%(asctime)s [%(levelname)s] %(message)s"
)

# Create and add console handler
console_handler = logging.StreamHandler()
console_handler.setLevel(logging.INFO)
console_handler.setFormatter(logging.Formatter("%(asctime)s [%(levelname)s] %(message)s"))

# Get the logger and add the console handler
logger = logging.getLogger(__name__)
logger.addHandler(console_handler)

# Default executable name for Ex05
DEFAULT_EXECUTABLE: str = "./Ex05.exe"
# Common ending sequence for displaying shape values and exiting
DEFAULT_ENDING: List[str] = ["1", "0", "1", "3"]

class Shape(Enum):
    """
    Enumeration of possible Ex05 shapes with their corresponding input codes.
    """
    CIRCLE = 0
    ARROW = 1
    TRIANGLE = 2
    RECTANGLE = 3
    QUADRANGLE = 4


def communicate_with_exe(
    inputs: List[str],
    executable_path: str = DEFAULT_EXECUTABLE,
    timeout: float = 1.0
) -> str:
    """
    Launches the Ex05.exe process, sends a list of inputs via stdin,
    enforces a timeout (default 1s), logs the output, and returns captured stdout.
    """
    try:
        proc = subprocess.Popen(
            [executable_path],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True
        )
        input_data = "\n".join(inputs) + "\n"
        logger.info("Running %s with inputs: %s", executable_path, inputs)
        try:
            stdout, stderr = proc.communicate(input=input_data, timeout=timeout)
        except subprocess.TimeoutExpired:
            proc.kill()
            stdout, stderr = proc.communicate()
            logger.error("%s timeout after %ss", executable_path, timeout)
        if stderr:
            logger.error("stderr from %s: %s", executable_path, stderr.strip())
        if stdout:
            logger.info("stdout from %s: %s", executable_path, stdout.strip())
        return stdout
    except FileNotFoundError:
        logger.error("Executable not found: %s", executable_path)
        return ""
    except Exception as e:
        logger.error("Error communicating with %s: %s", executable_path, e)
        return ""


def parse_expected_substring(expected: str) -> List[str]:
    """
    Splits the expected_substring into individual tokens using common delimiters.
    """
    tokens = re.split(r"[ ,;|\t]+", expected)
    return [tok for tok in tokens if tok]


def run_test(
    test_name: str,
    inputs: List[str],
    expected_substring: str,
    executable_path: str = DEFAULT_EXECUTABLE,
    timeout: float = 1.0
) -> None:
    """
    Runs a single test, logs PASS/FAIL, and exits on failure.
    """
    output = communicate_with_exe(inputs, executable_path, timeout)
    tokens = parse_expected_substring(expected_substring)

    for line in output.splitlines():
        if all(token in line for token in tokens):
            logger.info("%s: PASS", test_name)
            return

    # On failure, log test name and expected tokens only
    logger.error("%s: FAIL", test_name)
    logger.error("Expected tokens: %s", tokens)
    sys.exit(1)


def run_test_by_id(test_id: str, executable_path: str = DEFAULT_EXECUTABLE, timeout: float = 1.0) -> None:
    match str(test_id):
        case "1":
            run_test(
                test_name="Basic Circle",
                inputs=["0", str(Shape.CIRCLE.value), "50", "50", "50", "TestCircle"] + DEFAULT_ENDING,
                expected_substring="Circle  TestCircle  7850    314",
                executable_path=executable_path,
                timeout=timeout
            )
        case "2":
            run_test(
                test_name="Basic Rectangle",
                inputs=["0", str(Shape.RECTANGLE.value), "150", "10", "100", "50", "TestRectangle"] + DEFAULT_ENDING,
                expected_substring="Rectangle       TestRectangle       5000    300",
                executable_path=executable_path,
                timeout=timeout
            )
        case "3":
            run_test(
                test_name="Basic Triangle",
                inputs=["0", str(Shape.TRIANGLE.value), "450", "100", "350", "100", "350", "10", "TestTriangle"] + DEFAULT_ENDING,
                expected_substring="Triangle\tTestTriangle\t4500\t324.536",
                executable_path=executable_path,
                timeout=timeout
            )
        case "4":
            run_test(
                test_name="Basic Arrow",
                inputs=["0", str(Shape.ARROW.value), "380", "150", "120", "150", "TestArrow"] + DEFAULT_ENDING,
                expected_substring="Arrow TestArrow 0 260",
                executable_path=executable_path,
                timeout=timeout
            )
        case "5":
            run_test(
                test_name="Modify Circle",
                inputs=["0", str(Shape.CIRCLE.value), "50", "50", "50", "TestCircle"] + ["1", "0", "0", "200", "400"] + DEFAULT_ENDING,
                expected_substring="Circle  TestCircle  7850    314",
                executable_path=executable_path,
                timeout=timeout
            )
        case _:
            logger.error("Unknown test number: %s. Expected 1-5.", test_id)
            sys.exit(1)


if __name__ == "__main__":
    executable = DEFAULT_EXECUTABLE
    test_id = None

    for arg in sys.argv[1:]:
        if arg.isdigit():
            if arg in ["1", "2", "3", "4", "5"]:
                test_id = arg
            else:
                logger.error("Unknown test number: %s. Expected 1-5.", arg)
                sys.exit(1)
        else:
            executable = arg

    if test_id:
        run_test_by_id(test_id, executable_path=executable)
    else:
        logger.info("No test number specified. Running all tests (1-5) on %s...", executable)
        for i in range(1, 6):
            run_test_by_id(str(i), executable_path=executable)

    sys.exit(0)
