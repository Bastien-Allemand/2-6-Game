import os
import uuid
import xml.etree.ElementTree as ET

SRC_ROOT = "../src"
IDE_ROOT = "../ide"
PROJECTS = ["Core", "Engine", "Render", "Sandbox","IntoTheDark"]

def guid():
    return "{" + str(uuid.uuid4()).upper() + "}"

def get_files(src_dir):
    files = []
    for root, _, filenames in os.walk(src_dir):
        for f in filenames:
            if f.endswith((".cpp", ".h", ".hpp")):
                full = os.path.join(root, f)
                rel = os.path.relpath(full, src_dir).replace("\\", "/")
                files.append(rel)
    return files

def generate_filters(project):
    src_dir = os.path.join(SRC_ROOT, project)
    ide_dir = os.path.join(IDE_ROOT, project)
    files = get_files(src_dir)
    filters_file = os.path.join(ide_dir, f"{project}.vcxproj.filters")

    root = ET.Element("Project", ToolsVersion="4.0",
                      xmlns="http://schemas.microsoft.com/developer/msbuild/2003")
    ig_filters = ET.SubElement(root, "ItemGroup")
    created_filters = {}

    # Filtres racines
    for root_filter in ["Header Files", "Source Files"]:
        node = ET.SubElement(ig_filters, "Filter", Include=root_filter)
        ET.SubElement(node, "UniqueIdentifier").text = guid()
        created_filters[root_filter] = True

    # Crée tous les filtres enfants
    for file in files:
        ext = os.path.splitext(file)[1]
        root_filter = "Header Files" if ext in [".h", ".hpp"] else "Source Files"
        folder = os.path.dirname(file).replace("\\", "/")
        if folder:
            filt_name = f"{root_filter}/{folder}"
            if filt_name not in created_filters:
                node = ET.SubElement(ig_filters, "Filter", Include=filt_name)
                ET.SubElement(node, "UniqueIdentifier").text = guid()
                ET.SubElement(node, "FilterParent").text = root_filter
                created_filters[filt_name] = True

    # Ajoute les fichiers avec le filtre correct
    ig_files = ET.SubElement(root, "ItemGroup")
    for file in files:
        ext = os.path.splitext(file)[1]
        node_type = "ClCompile" if ext == ".cpp" else "ClInclude"
        file_win = file.replace("/", "\\")
        node = ET.SubElement(ig_files, node_type, Include=f"$(SolutionDir)..\\src\\{project}\\{file_win}")
        folder = os.path.dirname(file).replace("\\", "/")
        root_filter = "Header Files" if ext in [".h", ".hpp"] else "Source Files"
        filter_node = ET.SubElement(node, "Filter")
        filter_node.text = f"{root_filter}/{folder}" if folder else root_filter

    os.makedirs(os.path.dirname(filters_file), exist_ok=True)
    tree = ET.ElementTree(root)
    tree.write(filters_file, encoding="utf-8", xml_declaration=True)
    print(f"[OK] Filters générés pour {project} dans {filters_file}")

def main():
    for project in PROJECTS:
        generate_filters(project)

if __name__ == "__main__":
    main()