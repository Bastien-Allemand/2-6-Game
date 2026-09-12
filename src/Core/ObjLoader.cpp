#include "pch.h"
#include "ObjLoader.h"
#include "MtlParser.h"

#include "File.h"
#include <filesystem>

ObjLoader::ObjLoader(String const& _path) : m_File(nullptr)
{
	File* file = new File(_path, File::Type::READ_ONLY);
	m_File = file;
	m_path = _path;
}

ObjLoader::ObjLoader(String const&& _path) : m_File(nullptr)
{
	File* file = new File(_path, File::Type::READ_ONLY);
	m_File = file;
	m_path = _path;
}

ObjLoader::~ObjLoader()
{
	delete m_File;
}

void ObjLoader::ParseObj()
{
	SubMesh base;
	base.name = "default";
	subMeshs.push_back(base);

	while (!m_File->IsEnd())
	{
		String line = m_File->ReadLine();
		Vector<String> data = SplitString(line);

		if (data.size() <= 0)
			continue;

		if (data[0].size() == 1)
		{
			if (data[0] == "o") { LoadO(data); continue; }
			if (data[0] == "v") { LoadV(data); continue; }
			if (data[0] == "g") { LoadG(data); continue; }
			if (data[0] == "s") { LoadS(data); continue; }
			if (data[0] == "f") { LoadF(data); continue; }
		}
		else if (data[0].size() == 2)
		{
			if (data[0] == "vt") { LoadVT(data); continue; }
			if (data[0] == "vn") { LoadVN(data); continue; }
		}
		else
		{
			if (data[0] == "mtllib") { LoadMtllib(data); continue; }
			if (data[0] == "usemtl") { LoadUsemtl(data); continue; }

			Log(true, "Error Loading Obj line : " + std::to_string(m_File->GetCursor()));
		}
	}
}

void ObjLoader::LoadV(Vector<String> _line)
{
	if (_line[0] != "v") // check if its correct
	{
		Log(true, "the position that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	Vector<float> pos;
	for (String info : _line)
		if (info != "" && IsStringANumber(info)) // check if its a number and not empty
			pos.push_back(std::stof(info));
	if (pos.size() == 3)
	{
		globalData.pos.push_back({ pos[0],pos[1],pos[2] });
	}
	else
	{
		Log(true, "Error Loading Obj line : " + std::to_string(m_File->GetCursor()) + "v contains to many characters only the 3 first were loaded");
	}
}

void ObjLoader::LoadVT(Vector<String> _line)
{
	if (_line[0] != "vt")
	{
		Log(true, "the position that is trying to be loaded is incorrect");
		return;
	}

	_line.erase(_line.begin());
	Vector<float> pos;
	for (String info : _line)
	{
		if (info != "" && IsStringANumber(info))
			pos.push_back(std::stof(info));
	}

	if (pos.size() >= 2)
	{
		// u,v utilisés ; w (optionnel) ignoré
		globalData.tex.push_back({ pos[0], pos[1] });
	}
	else
	{
		Log(true, "Error Loading Obj line : " + std::to_string(m_File->GetCursor()) + " vt contains not enough characters");
		return;
	}

	// Erreur seulement si plus de 3 composantes
	if (pos.size() > 3)
	{
		Log(true, "Error Loading Obj line : " + std::to_string(m_File->GetCursor()) + " vt contains too many characters");
	}
}

void ObjLoader::LoadVN(Vector<String> _line)
{
	if (_line[0] != "vn") // check if its correct
	{
		Log(true, "the position that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	Vector<float> pos;
	for (String info : _line)
		if (info != "" && IsStringANumber(info)) // check if its a number and not empty
			pos.push_back(std::stof(info));
	if (pos.size() == 3)
	{
		globalData.normal.push_back({ pos[0],pos[1],pos[2] });
	}
	else
	{
		Log(true, "Error Loading Obj line : " + std::to_string(m_File->GetCursor()) + "vn contains to many characters only the 3 first were loaded");
	}
}

void ObjLoader::LoadO(Vector<String> _line)
{
	if (_line[0] != "o") // check if its correct
	{
		Log(true, "the name that is trying to be loaded is invalide");
		return;
	}
	_line.erase(_line.begin()); //remove index

	String name;
	for (String data : _line)
	{
		if (data == "")//restore spaces
			data = " ";

		name += data;
	}
	SubMesh newSubMesh;
	newSubMesh.name = name;
	newSubMesh.smoothingGroup = globalData.currentSmoothingGroup;
	subMeshs.push_back(newSubMesh);
}

void ObjLoader::LoadG(Vector<String> _line)
{
	if (_line[0] != "g") // check if its correct
	{
		Log(true, "the group that is trying to be loaded is invalide");
		return;
	}
	_line.erase(_line.begin()); //remove index
	_line = EmptyRemover(_line);

	globalData.currentGroup.clear();

	for (String group : _line) // set a new list of groups
	{
		globalData.currentGroup.push_back(group);
	}
}

void ObjLoader::LoadS(Vector<String> _line)
{
	if (_line[0] != "s") // check if its correct
	{
		Log(true, "the Smoothing Group that is trying to be loaded is invalide");
		return;
	}
	_line.erase(_line.begin()); //remove index
	if (_line[0] == "off" || _line[0] == "0")
		globalData.currentSmoothingGroup = 0;
	else
		globalData.currentSmoothingGroup = std::stoi(_line[0]);
}

void ObjLoader::LoadF(Vector<String> _line)
{
	if (_line[0] != "f")
	{
		Log(true, "the face that is trying to be loaded is invalide");
		return;
	}

	_line.erase(_line.begin());
	_line = EmptyRemover(_line);

	Face face;
	face.group = globalData.currentGroup;

	for (String index : _line)
	{
		Vector<String> value = SplitString(index, '/');
		if (value.size() < 3) continue;

		Format format;
		format.vindex = std::stoi(value[0]) - 1;
		format.vtindex = std::stoi(value[1]) - 1;
		format.vnindex = std::stoi(value[2]) - 1;

		face.index.push_back(format);
	}

	subMeshs.back().indices.push_back(face);
}

void ObjLoader::LoadMtllib(Vector<String> _line)
{
	if (_line[0] != "mtllib")
	{
		Log(true, "the mtl lib that is trying to be loaded is invalide");
		return;
	}

	_line.erase(_line.begin());

	String relPath;
	size_t index = m_path.find_last_of('/');
	for (int i = 0; i < index; i++)
	{
		relPath += m_path[i];
	}
	relPath += '/';
	String temp;
	for (String i : _line)
	{
		if (i == "")
			i = " ";
		temp += " " + i;
	}
	if (!temp.empty())
		temp.erase(temp.begin());

	relPath += temp;

	std::filesystem::path mtlPath(relPath);

	// Si chemin relatif, le résoudre par rapport au dossier du .obj
	if (mtlPath.is_relative())
	{
		std::filesystem::path objPath(m_path);
		mtlPath = objPath.parent_path() / mtlPath;
	}

	MtlParser mtl(mtlPath.string());
	materials.merge(mtl.Parse());
}

void ObjLoader::LoadUsemtl(Vector<String> _line)
{
	if (_line[0] != "usemtl")
	{
		Log(true, "the material that is trying to be loaded is invalide");
		return;
	}
	_line.erase(_line.begin());

	String name;
	for (String i : _line)
	{
		if (i == "")
			i = " ";
		name += " " + i;
	}
	if (!name.empty())
		name.erase(name.begin());

	auto it = materials.find(name);
	if (it != materials.end())
	{
		subMeshs.back().material.push_back(it->second);
	}
	else
	{
		Log(true, "usemtl not found in loaded materials: " + name);
	}
}
