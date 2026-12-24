"""Allow `python -m doa3_importer ...` execution."""
import sys

from .cli import main

if __name__ == "__main__":
    sys.exit(main())
