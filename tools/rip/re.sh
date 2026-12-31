cd $(dirname "$0")
timeout 3000 ../../work/venv/bin/python match.py all > ../../work/rip/match2.log 2>&1; head -${1:-5} ../../work/rip/match2.log
