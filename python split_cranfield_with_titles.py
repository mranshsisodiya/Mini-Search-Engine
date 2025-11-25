import os

input_file = "cran.all.1400"   # Path to the Cranfield dataset file
output_dir = "docs"            # Folder for output .txt files

os.makedirs(output_dir, exist_ok=True)

with open(input_file, "r", encoding="utf-8") as f:
    content = f.read()

# Split by document marker ".I "
docs = content.split(".I ")[1:]

for doc in docs:
    lines = doc.strip().split("\n")

    doc_id = lines[0].strip()  # document ID
    text = "\n".join(lines[1:])

    # Extract sections
    title, author, abstract = "", "", ""
    if ".T" in text:
        parts = text.split(".T")[1]
        if ".A" in parts:
            title = parts.split(".A")[0].strip()
            parts = parts.split(".A")[1]
            if ".W" in parts:
                author = parts.split(".W")[0].strip()
                abstract = parts.split(".W")[1].strip()
            else:
                author = parts.strip()
        else:
            title = parts.strip()

    # Combine content
    full_text = ""
    if title:
        full_text += f"Title: {title}\n"
    if author:
        full_text += f"Authors: {author}\n"
    if abstract:
        full_text += f"Abstract: {abstract}\n"
    else:
        full_text += "\n"

    # Write to file
    file_path = os.path.join(output_dir, f"doc{doc_id}.txt")
    with open(file_path, "w", encoding="utf-8") as out:
        out.write(full_text.strip())

print(f"✅ Successfully created {len(docs)} text files in '{output_dir}/'")
