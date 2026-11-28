# ; GPL-3.0 license only. Copyright (c) 2026 someVeryCoolProgrammer.
find . -type f -name "*.c" -exec clang-format -i {} +

ruff format .
ruff check --fix
