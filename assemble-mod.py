import glob
import os
import re
from pathlib import Path

# A line of mod-settings.yml: `- Key: value` or `$name: value`.
SETTINGS_LINE = re.compile(r'(- |\$)(\w+):(?: (.*))?')


def unquote(value):
    return value[1:-1] if len(value) > 1 and value[0] == value[-1] == '"' else value


def read_settings(mod_settings_contents):
    """Reads mod-settings.yml for the README: a list of groups with their settings.

    Knows just the shape that file has: a group at the margin, its settings two
    spaces in and then its own `$name`, or a setting without a group at the
    margin. Windhawk 2.0 finds the ranges, sliders and color pickers in the
    `#!` lines, which are comments to Windhawk 1.x.
    """
    groups = []
    group = setting = text_of = None
    text_indent = 0
    for number, line in enumerate(mod_settings_contents.splitlines(), 1):
        content = line.strip()
        indent = len(line) - len(line.lstrip(' '))
        # A text that begins with |- goes on for as long as its lines are
        # indented further.
        if text_of and indent > text_indent:
            text_of['description'] = f"{text_of['description']} {content}".strip()
            continue
        text_of = None

        match = SETTINGS_LINE.fullmatch(content.removeprefix('#! '))
        if not match:
            if content and not content.startswith('#'):
                raise ValueError(f"mod-settings.yml, line {number}: can't read {line!r}")
            continue
        marker, key, value = match.groups()

        if marker == '$':
            target = group if group['key'] and indent == 2 else setting
            if value == '|-':
                text_of, text_indent = target, indent
            elif value:
                target[key] = unquote(value)
        elif indent == 0 and value is None:
            group = {'key': key, 'name': '', 'settings': []}
            groups.append(group)
        elif indent == 0 or (indent == 2 and group['key']):
            if indent == 0 and (group is None or group['key']):
                group = {'key': '', 'name': 'Other', 'settings': []}
                groups.append(group)
            setting = {'key': key, 'value': unquote(value), 'name': '', 'description': '', 'options': []}
            group['settings'].append(setting)
        else:
            setting['options'].append((key, unquote(value)))
    return groups


def describe_accepted_values(setting):
    value = setting['value']
    if setting['options']:
        return ', '.join(
            f"`{key}` ({label}{'; the default' if key == value else ''})" for key, label in setting['options'])

    if value in ('true', 'false'):
        accepted = 'Boolean (true/false)'
    elif re.fullmatch(r'-?\d+', value):
        accepted = 'Whole number'
        if 'max' in setting:
            accepted += f" from {setting['min']} to {setting['max']}"
        elif 'min' in setting:
            accepted += f", {setting['min']} or more"
    else:
        accepted = 'Color' if setting.get('format', '').startswith('color') else 'Text'
    if 'Default is' not in setting['description']:
        accepted += f", `{value}` by default" if value else ', empty by default'
    return accepted


def generate_options_tables(mod_settings_contents):
    def table_row(*cells):
        return '| ' + ' | '.join(cell.replace('\\', '\\\\').replace('|', '\\|') for cell in cells) + ' |'

    tables = []
    for group in read_settings(mod_settings_contents):
        prefix = f"{group['key']}." if group['key'] else ''
        rows = [
            table_row(f"`{prefix}{setting['key']}`", setting['name'], setting['description'],
                      describe_accepted_values(setting))
            for setting in group['settings']
        ]
        tables.append('\n'.join([
            f"### {group['name']}",
            '',
            '| Property | Name | Description | Accepted values |',
            '| --- | --- | --- | --- |',
            *rows,
        ]))
    return '\n\n'.join(tables)


def remove_options_section(readme_contents):
    pattern = re.compile(r"(?:^|\n)#\s*Options\b.*?(?=\n##\s|\Z)", re.DOTALL)
    new_contents, _ = pattern.subn("\n", readme_contents)
    return new_contents.strip()


def read_file(path):
    with open(path, 'r', encoding='utf-8') as f:
        contents = f.read()
    return contents


def remove_cpp_comments(code: str) -> str:
    code = re.sub(r'/\*.*?\*/', '', code, flags=re.DOTALL)
    code = re.sub(r'//.*', '', code)
    code = '\n'.join(line for line in (l.strip() for l in code.splitlines()) if line)
    return code


def write_file(path, content):
    with open(path, 'w') as f:
        f.write(content)


def get_next_patch_version(version_file_path):
    if not os.path.exists(version_file_path):
        write_file(version_file_path, '0')
        return 0
    with open(version_file_path, 'r+') as f:
        try:
            patch = int(f.read().strip())
        except ValueError:
            patch = 0
        patch += 1
        f.seek(0)
        f.write(str(patch))
        f.truncate()
    return patch


def get_next_patch_version(version_file_path):
    if not os.path.exists(version_file_path):
        return 0
    with open(version_file_path, 'r') as f:
        last_version = f.read().strip()
    try:
        major_minor_file, patch_file = last_version.rsplit('.', 1)
        patch_file = int(patch_file)
    except ValueError:
        # fallback in case of malformed version file
        return 0
    return patch_file + 1


def get_compiler_options_string(base_dir: Path):
    txt_dir = Path(base_dir / "dependencies" / "modified-dependencies" / "compiler-options-dump")
    options = dict.fromkeys(
        option
        for txt in txt_dir.rglob("*.txt")
        for option in txt.read_text(encoding="utf-8").split()
    )

    flags_to_remove = {"-Wl,--export-all-symbols", "-DWINVER=0x0A00"}

    options = [
        flag for flag in options
        if flag not in flags_to_remove
    ]

    compiler_options = " ".join(options)
    print(txt_dir)
    return compiler_options


FORK_VERSION_SUFFIX = "-vo"


def main(major_minor="1.0"):
    base_dir = Path(os.path.dirname(os.path.abspath(__file__)))
    version_file_path = os.path.join(base_dir, 'mod-parts', 'mod-build-version.txt')

    if os.path.exists(version_file_path):
        with open(version_file_path, 'r') as f:
            current_version = f.read().strip()
        current_major_minor = '.'.join(current_version.split('.')[:2])
    else:
        current_major_minor = None

    if current_major_minor != major_minor:
        patch = 0  # reset patch
    else:
        patch = get_next_patch_version(version_file_path)

    version = f"{major_minor}.{patch}"

    with open(version_file_path, 'w') as f:
        f.write(version)

    # Fork marker on the displayed version only. mod-build-version.txt keeps the
    # bare major.minor.patch because get_next_patch_version() parses it back, so
    # the upstream base this fork is built on stays readable at a glance.
    display_version = f"{version}{FORK_VERSION_SUFFIX}"

    readme_path = os.path.join(base_dir, 'README.md')
    dependencies_dir_path = os.path.join(base_dir, 'dependencies', 'modified-dependencies')
    output_path = os.path.join(base_dir, 'assembled-mod.cpp')

    readme_contents = read_file(readme_path)
    header_contents = read_file(os.path.join(base_dir, 'mod-parts', 'win-dock-mod-header.txt'))
    mod_settings_contents = read_file(os.path.join(base_dir, 'mod-parts', 'mod-settings.yml'))

    options_tables = generate_options_tables(mod_settings_contents)
    options_section = f"# Options\n\n{options_tables}\n"

    readme_no_options = remove_options_section(readme_contents)
    new_readme_contents = f"{readme_no_options}\n\n{options_section}".strip()
    with open(readme_path, 'w', encoding='utf-8') as f:
        f.write(new_readme_contents)

    new_readme_for_header = new_readme_contents  # Use the updated README
    header_contents = header_contents.replace('{compiler_options}', get_compiler_options_string(base_dir))
    header_contents = header_contents.replace('{read_me_contents}', new_readme_for_header.strip())
    header_contents = header_contents.replace('{mod_settings}', mod_settings_contents.strip())
    header_contents = header_contents.replace('{version_code}', display_version)

    merged_contents = header_contents + "\n\n"
    for cpp_file_path in glob.glob(os.path.join(dependencies_dir_path, '*.cpp')):
        with open(cpp_file_path, 'r', encoding='utf-8') as f:
            cpp_contents = f.read()
            merged_contents += f"{cpp_contents}\n\n"

    merged_contents = f"""
    
{merged_contents.strip()}

{read_file(os.path.join(base_dir, 'mod-parts', 'windhawk-brush.cpp')).strip()}

{read_file(os.path.join(base_dir, 'mod-parts', 'win-dock-mod.cpp')).strip()}

"""

    merged_contents = merged_contents.replace("LoadLibrary(L", "GetModuleHandle(L")
    # formating
    # merged_contents= re.sub(r'//.*$', '', merged_contents, flags=re.MULTILINE)
    merged_contents = re.sub(r'[ \t]*\n', '\n', merged_contents)  # remove whitespace-only lines
    merged_contents = re.sub(r'\n+', '\n', merged_contents).strip()
    # merged_contents = merged_contents.replace(") {", ") {\n  Wh_Log(L\".\");\n")
    with open(output_path, 'w', encoding='utf-8') as f:
        f.write(merged_contents)

    with open(os.path.join(base_dir, 'taskbar-dock-like.wh.cpp'), 'w', encoding='utf-8') as f:
        f.write(merged_contents)

    print("Saved assembled mod")


if __name__ == '__main__':
    from dependencies import main as fetcher

    fetcher.process_all_mods()
    main(major_minor="1.5")
