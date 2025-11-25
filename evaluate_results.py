# evaluate_results.py
import csv
import math

# load results.csv produced earlier (qid,"docA docB ...")
results_file = "results.csv"
qrel_file = "cranqrel"

# read results
results = {}
with open(results_file, newline='', encoding='utf-8') as f:
    rdr = csv.DictReader(f)
    for r in rdr:
        qid = r['qid'].strip()
        retrieved = r['retrieved'].strip()
        if retrieved == "":
            results[qid] = []
        else:
            results[qid] = retrieved.split()

# read qrel
qrels = {}
with open(qrel_file, "r", encoding='utf-8', errors='ignore') as f:
    for line in f:
        parts = line.split()
        if not parts: continue
        qid = parts[0]
        docid = parts[-1]  # numeric id
        fname = f"doc{docid}.txt"
        qrels.setdefault(qid, set()).add(fname)

# metric helpers
def precision_at_k(relevant, retrieved, k):
    if not retrieved: return 0.0
    retrieved_k = retrieved[:k]
    rel_ret = sum(1 for d in retrieved_k if d in relevant)
    return rel_ret / len(retrieved_k)

def recall(relevant, retrieved):
    if not relevant: return 0.0
    rel_ret = sum(1 for d in retrieved if d in relevant)
    return rel_ret / len(relevant)

def average_precision(relevant, retrieved):
    if not relevant: return 0.0
    hits = 0
    sum_prec = 0.0
    for i, d in enumerate(retrieved, start=1):
        if d in relevant:
            hits += 1
            sum_prec += hits / i
    return sum_prec / len(relevant)

def ndcg_at_k(relevant, retrieved, k=10):
    dcg = 0.0
    for i, d in enumerate(retrieved[:k], start=1):
        rel = 1 if d in relevant else 0
        dcg += (2**rel - 1) / math.log2(i + 1)
    # ideal DCG
    ideal_rels = min(len(relevant), k)
    idcg = sum((2**1 - 1) / math.log2(i + 1) for i in range(1, ideal_rels+1))
    return dcg / idcg if idcg>0 else 0.0

# compute across queries
Ps, Rs, Fs, APs, NDCGs = [], [], [], [], []
for qid, retrieved in results.items():
    relevant = qrels.get(qid, set())
    P = precision_at_k(relevant, retrieved, k=10)
    R = recall(relevant, retrieved)
    F = (2*P*R/(P+R)) if (P+R)>0 else 0.0
    AP = average_precision(relevant, retrieved)
    N = ndcg_at_k(relevant, retrieved, k=10)
    Ps.append(P); Rs.append(R); Fs.append(F); APs.append(AP); NDCGs.append(N)

n = len(Ps)
print(f"Queries evaluated: {n}")
print(f"Precision@10: {sum(Ps)/n:.4f}")
print(f"Recall:       {sum(Rs)/n:.4f}")
print(f"F1:           {sum(Fs)/n:.4f}")
print(f"MAP:          {sum(APs)/n:.4f}")
print(f"NDCG@10:      {sum(NDCGs)/n:.4f}")
