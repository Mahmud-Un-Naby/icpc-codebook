import re
from pathlib import Path

def clean_and_compact_header(content: str) -> str:
    # Match leading whitespace and the first block comment (/* ... */ or /** ... */)
    block_match = re.match(r'^(\s*)/\*\*?([\s\S]*?)(\*/)', content)
    if not block_match:
        return content

    leading_ws, body, close_tag = block_match.groups()

    # Remove Author, Date, Source, and License lines
    target_line_pattern = re.compile(
        r'^[ \t]*\*?[ \t]*(?:Author|Date|Source|License):.*(?:\r?\n|$)',
        re.MULTILINE
    )
    cleaned_body = target_line_pattern.sub('', body)

    # Split into lines and strip trailing whitespace on each line
    lines = [line.rstrip() for line in cleaned_body.splitlines()]

    # Remove empty or standalone '*' lines at the very start and end of the block
    while lines and re.match(r'^\s*\*?\s*$', lines[0]):
        lines.pop(0)
    while lines and re.match(r'^\s*\*?\s*$', lines[-1]):
        lines.pop()

    # If all lines inside the comment were removed, drop the empty comment block completely
    if not lines:
        return leading_ws + content[block_match.end():].lstrip('\r\n')

    # Always use a single-star '/* ' opening tag on the first line of text
    lines[0] = re.sub(r'^\s*\*?\s*', '/* ', lines[0])

    # Append the closing tag (*/) onto the last line of text
    lines[-1] = f'{lines[-1]} {close_tag}'

    compacted_header = leading_ws + '\n'.join(lines)
    return compacted_header + content[block_match.end():]

def main():
    target_dir = Path("./codes")
    
    if not target_dir.exists() or not target_dir.is_dir():
        print(f"Error: Directory '{target_dir}' not found.")
        return

    cpp_files = list(target_dir.glob("*.cpp"))
    
    if not cpp_files:
        print("No .cpp files found in ./codes")
        return

    modified_count = 0

    for file_path in cpp_files:
        original_text = file_path.read_text(encoding="utf-8", errors="ignore")
        cleaned_text = clean_and_compact_header(original_text)
        
        if cleaned_text != original_text:
            file_path.write_text(cleaned_text, encoding="utf-8")
            print(f"Cleaned: {file_path.name}")
            modified_count += 1
        else:
            print(f"Skipped (no changes needed): {file_path.name}")

    print(f"\nDone! Modified {modified_count} out of {len(cpp_files)} files.")

if __name__ == "__main__":
    main()