P="../../work/venv/bin/python"
$P own.py | tr ' ' '\n' | grep -E "^m0(7|8|9)" | paste -sd' '; $P gendata.py && $P link.py 2>&1 | grep -i "rror\|warn\|^bad\|^gap\|^data"; $P lcmp.py
