"""`python -m doa2u_importer ...` (DOA2U phase 2 plan, Task 13c; ledger Q13.8): see cli.py."""
import sys

from .cli import main

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
