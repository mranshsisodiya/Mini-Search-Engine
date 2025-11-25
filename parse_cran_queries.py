# parse_cran_queries.py
import os

inp = "cran.qry"
out = "queries.txt"
with open(inp, "r", encoding="utf-8", errors="ignore") as f:
    text = f.read()

# Cran queries are blocks like:
# .I 1
# .W
# What is ...
queries = text.split(".I ")[1:]
with open(out, "w", encoding="utf-8") as o:
    for q in queries:
        lines = q.strip().splitlines()
        qid = lines[0].strip()
        # find .W and take text after it
        if ".W" in q:
            body = q.split(".W",1)[1].strip()
            body = " ".join(body.split())  # single-line query
            o.write(f"{qid}\t{body}\n")
print(f"Wrote queries to {out}")
