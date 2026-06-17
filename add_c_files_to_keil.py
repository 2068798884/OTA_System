#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
批量将文件夹内的所有 .c 文件添加到 Keil 工程（.uvprojx）中，
按目录结构创建平级的 Group（组名包含路径，如 "src/core"），
每个 File 节点包含 FileName, FileType(1), FilePath 和一个空 FileOption 以防止 Keil 重置 FileType。

用法：
    python add_c_files_to_keil.py <工程文件路径> <要添加的根文件夹路径>

示例：
    python add_c_files_to_keil.py ./project.uvprojx ../lvgl/src
"""

import os
import sys
import xml.etree.ElementTree as ET

def get_relative_path(project_dir, target_file):
    try:
        rel = os.path.relpath(target_file, project_dir)
        rel = rel.replace('/', '\\')
        return rel
    except ValueError:
        return target_file

def find_or_create_flat_group(groups_root, group_name):
    """
    在 Groups 根节点下查找或创建名称为 group_name 的 Group（平级，不嵌套），
    并添加 GroupOption 确保参与构建。
    """
    for child in groups_root.findall('Group'):
        gname = child.find('GroupName')
        if gname is not None and gname.text == group_name:
            return child
    # 不存在则创建
    new_group = ET.SubElement(groups_root, 'Group')
    name_elem = ET.SubElement(new_group, 'GroupName')
    name_elem.text = group_name

    # 添加 GroupOption（确保组参与构建）
    group_option = ET.SubElement(new_group, 'GroupOption')
    common_prop = ET.SubElement(group_option, 'CommonProperty')
    ET.SubElement(common_prop, 'UseCPPCompiler').text = '0'
    ET.SubElement(common_prop, 'RVCTCodeConst').text = '0'
    ET.SubElement(common_prop, 'RVCTZI').text = '0'
    ET.SubElement(common_prop, 'RVCTOtherData').text = '0'
    ET.SubElement(common_prop, 'ModuleSelection').text = '0'
    ET.SubElement(common_prop, 'IncludeInBuild').text = '1'
    ET.SubElement(common_prop, 'AlwaysBuild').text = '2'
    ET.SubElement(common_prop, 'GenerateAssemblyFile').text = '2'
    ET.SubElement(common_prop, 'AssembleAssemblyFile').text = '2'
    ET.SubElement(common_prop, 'PublicsOnly').text = '2'
    ET.SubElement(common_prop, 'StopOnExitCode').text = '3'
    ET.SubElement(common_prop, 'CustomArgument').text = ''
    ET.SubElement(common_prop, 'IncludeLibraryModules').text = ''
    ET.SubElement(common_prop, 'ComprImg').text = '1'

    # 添加 GroupArmAds（参考正常工程）
    group_arm_ads = ET.SubElement(group_option, 'GroupArmAds')
    cads = ET.SubElement(group_arm_ads, 'Cads')
    ET.SubElement(cads, 'interw').text = '2'
    ET.SubElement(cads, 'Optim').text = '0'
    ET.SubElement(cads, 'oTime').text = '2'
    ET.SubElement(cads, 'SplitLS').text = '2'
    ET.SubElement(cads, 'OneElfS').text = '2'
    ET.SubElement(cads, 'Strict').text = '2'
    ET.SubElement(cads, 'EnumInt').text = '2'
    ET.SubElement(cads, 'PlainCh').text = '2'
    ET.SubElement(cads, 'Ropi').text = '2'
    ET.SubElement(cads, 'Rwpi').text = '2'
    ET.SubElement(cads, 'wLevel').text = '4'
    ET.SubElement(cads, 'uThumb').text = '2'
    ET.SubElement(cads, 'uSurpInc').text = '2'
    ET.SubElement(cads, 'uC99').text = '2'
    ET.SubElement(cads, 'useXO').text = '2'
    ET.SubElement(cads, 'v6Lang').text = '0'
    ET.SubElement(cads, 'v6LangP').text = '0'
    ET.SubElement(cads, 'vShortEn').text = '2'
    ET.SubElement(cads, 'vShortWch').text = '2'
    ET.SubElement(cads, 'v6Lto').text = '2'
    ET.SubElement(cads, 'v6WtE').text = '2'
    ET.SubElement(cads, 'v6Rtti').text = '2'
    various = ET.SubElement(cads, 'VariousControls')
    ET.SubElement(various, 'MiscControls').text = ''
    ET.SubElement(various, 'Define').text = ''
    ET.SubElement(various, 'Undefine').text = ''
    ET.SubElement(various, 'IncludePath').text = ''

    aads = ET.SubElement(group_arm_ads, 'Aads')
    ET.SubElement(aads, 'interw').text = '2'
    ET.SubElement(aads, 'Ropi').text = '2'
    ET.SubElement(aads, 'Rwpi').text = '2'
    ET.SubElement(aads, 'thumb').text = '2'
    ET.SubElement(aads, 'SplitLS').text = '2'
    ET.SubElement(aads, 'SwStkChk').text = '2'
    ET.SubElement(aads, 'NoWarn').text = '2'
    ET.SubElement(aads, 'uSurpInc').text = '2'
    ET.SubElement(aads, 'useXO').text = '2'
    ET.SubElement(aads, 'uClangAs').text = '2'
    various2 = ET.SubElement(aads, 'VariousControls')
    ET.SubElement(various2, 'MiscControls').text = ''
    ET.SubElement(various2, 'Define').text = ''
    ET.SubElement(various2, 'Undefine').text = ''
    ET.SubElement(various2, 'IncludePath').text = ''

    files_elem = ET.SubElement(new_group, 'Files')
    return new_group

def add_file_to_group(group_elem, file_path, project_dir):
    files_elem = group_elem.find('Files')
    if files_elem is None:
        files_elem = ET.SubElement(group_elem, 'Files')
    new_rel = get_relative_path(project_dir, file_path)
    # 去重
    for file_node in files_elem.findall('File'):
        fp = file_node.find('FilePath')
        if fp is not None and fp.text == new_rel:
            return
    file_elem = ET.SubElement(files_elem, 'File')
    file_name_elem = ET.SubElement(file_elem, 'FileName')
    file_name_elem.text = os.path.basename(file_path)
    file_path_elem = ET.SubElement(file_elem, 'FilePath')
    file_path_elem.text = new_rel
    # FileType = 1
    file_type_elem = ET.SubElement(file_elem, 'FileType')
    file_type_elem.text = '1'
    # 关键：添加一个空的 FileOption，防止 Keil 重置 FileType
    ET.SubElement(file_elem, 'FileOption')
    print(f"  [添加] {new_rel} -> 组: {group_elem.find('GroupName').text}")

def add_files_by_path(project_dir, groups_root, src_root, root_group_name):
    """遍历所有 .c 文件，按相对路径创建平级组（组名包含路径）"""
    for dirpath, dirnames, filenames in os.walk(src_root):
        for f in filenames:
            if f.lower().endswith('.c'):
                full_path = os.path.join(dirpath, f)
                rel_dir = os.path.relpath(dirpath, src_root)
                if rel_dir == '.':
                    group_name = root_group_name
                else:
                    group_name = root_group_name + '/' + rel_dir.replace(os.sep, '/')
                group_elem = find_or_create_flat_group(groups_root, group_name)
                add_file_to_group(group_elem, full_path, project_dir)

def remove_group(groups_root, group_name):
    """删除根节点下名称为 group_name 的组"""
    for child in list(groups_root.findall('Group')):
        gname = child.find('GroupName')
        if gname is not None and gname.text == group_name:
            groups_root.remove(child)
            print(f"已删除旧组 '{group_name}'")
            return

def main():
    if len(sys.argv) < 3:
        print(__doc__)
        sys.exit(1)

    proj_path = sys.argv[1]
    src_root = sys.argv[2]

    if not os.path.isfile(proj_path):
        print(f"错误：工程文件不存在: {proj_path}")
        sys.exit(1)
    if not os.path.isdir(src_root):
        print(f"错误：源文件夹不存在: {src_root}")
        sys.exit(1)

    tree = ET.parse(proj_path)
    root = tree.getroot()

    targets = root.find('Targets')
    if targets is None:
        print("错误：未找到 Targets 节点")
        sys.exit(1)
    target = targets.find('Target')
    if target is None:
        print("错误：未找到 Target 节点")
        sys.exit(1)

    groups = target.find('Groups')
    if groups is None:
        groups = ET.SubElement(target, 'Groups')

    root_group_name = os.path.basename(os.path.normpath(src_root))

    # 删除旧的同名组（避免残留）
    remove_group(groups, root_group_name)

    project_dir = os.path.dirname(proj_path)
    print(f"添加文件到平级组（组名格式: {root_group_name}/子路径）...")
    add_files_by_path(project_dir, groups, src_root, root_group_name)

    # 保存
    try:
        ET.indent(tree, space="  ")
    except AttributeError:
        pass

    tree.write(proj_path, encoding='utf-8', xml_declaration=True)
    print("完成！工程已更新。")

if __name__ == '__main__':
    main()