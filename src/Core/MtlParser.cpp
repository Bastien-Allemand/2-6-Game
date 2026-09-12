#include "pch.h"
#include "MtlParser.h"

#include "File.h"
#include "Utils.h"
#include <filesystem>

MtlParser::MtlParser(const String& _filePath)
{
	m_file = new File(_filePath, File::Type::READ_ONLY);
	if (!m_file->IsOpened())
		Log(true, "Loading Resources");

	std::filesystem::path p(_filePath);
	m_baseDirectory = p.parent_path().string();
}

MtlParser::~MtlParser()
{
	if (m_file != nullptr)
	{
		if (m_file->IsOpened())
		{
			m_file->Close();
		}
		delete(m_file);
		m_file = nullptr;
	}
}

UnOrderedMap<String, MtlMaterial> MtlParser::Parse()
{
	m_materialMap.clear();

	if (m_file == nullptr || !m_file->IsOpened())
	{
		Log(true, "MTL parser: file not opened.");
		return m_materialMap;
	}

	while (m_file->GetCursor() < m_file->GetSize())
	{
		String line = m_file->ReadLine();

		for (char& c : line)
		{
			if (c == '\t')
				c = ' ';
		}

		Vector<String> data = SplitString(line);
		data = EmptyRemover(data);

		if (data.empty() || data[0].empty() || data[0][0] == '#')
			continue;

		if (data[0] == "newmtl")
			LoadNewMtl(data);
		else if (data[0] == "Ns")
			LoadNS(data);
		else if (data[0] == "Ka")
			LoadKA(data);
		else if (data[0] == "Kd")
			LoadKD(data);
		else if (data[0] == "Ks")
			LoadKS(data);
		else if (data[0] == "Ke")
			LoadKE(data);
		else if (data[0] == "Ni")
			LoadNI(data);
		else if (data[0] == "d")
			LoadD(data);
		else if (data[0] == "illum")
			LoadIllum(data);
		else if (data[0] == "map_Ka")
			LoadMap_KA(data);
		else if (data[0] == "map_Kd")
			LoadMap_KD(data);
		else if (data[0] == "map_Ks")
			LoadMap_KS(data);
		else if (data[0] == "map_Ns")
			LoadMap_NS(data);
		else if (data[0] == "map_d")
			LoadMap_D(data);
		else if (data[0] == "map_Tr")
			LoadMap_TR(data);
		else if (data[0] == "map_bump" || data[0] == "bump")
			LoadMap_BUMP(data);
		else if (data[0] == "map_disp")
			LoadMap_DISP(data);
		else if (data[0] == "map_decal")
			LoadMap_DECAL(data);
		else if (data[0] == "map_refl")
			LoadMap_REFL(data);
		else if (data[0] == "map_Ke")
			LoadMap_KE(data);
	}

	return m_materialMap;
}

void MtlParser::LoadNewMtl(Vector<String> _line)
{
	if (_line[0] != "newmtl")
	{
		Log(true, "the material name that is trying to be loaded is incorrect");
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

	m_currentMaterial = name;

	m_materialMap[m_currentMaterial];
}

void MtlParser::LoadNS(Vector<String> _line)
{
	if (_line[0] != "Ns") // check if its correct
	{
		Log(true, "the specular Exponent that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	if (_line.size() < 1)
	{
		Log(true, "the specular Exponent that is trying to be loaded is missing information");
		return;
	}

	m_materialMap[m_currentMaterial].specularExponent = std::stof(_line[0]);
}

void MtlParser::LoadKA(Vector<String> _line)
{
	if (_line[0] != "Ka") // check if its correct
	{
		Log(true, "the Ambient Color that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	if (_line.size() < 3)
	{
		Log(true, "the Ambient Color that is trying to be loaded is missing information");
		return;
	}

	Vector3f color = { std::stof(_line[0]),std::stof(_line[1]),std::stof(_line[2]) };
	m_materialMap[m_currentMaterial].ambientColor = color;
}

void MtlParser::LoadKD(Vector<String> _line)
{
	if (_line[0] != "Kd") // check if its correct
	{
		Log(true, "the Diffuse Color that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	if (_line.size() < 3)
	{
		Log(true, "the Diffuse Color that is trying to be loaded is missing information");
		return;
	}
	Vector3f color = { std::stof(_line[0]),std::stof(_line[1]),std::stof(_line[2]) };
	m_materialMap[m_currentMaterial].diffuseColor = color;
}

void MtlParser::LoadKS(Vector<String> _line)
{
	if (_line[0] != "Ks") // check if its correct
	{
		Log(true, "the Specular Color that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	if (_line.size() < 3)
	{
		Log(true, "the Specular Color that is trying to be loaded is missing information");
		return;
	}
	Vector3f color = { std::stof(_line[0]),std::stof(_line[1]),std::stof(_line[2]) };
	m_materialMap[m_currentMaterial].specularColor = color;
}

void MtlParser::LoadKE(Vector<String> _line)
{
	if (_line[0] != "Ke") // check if its correct
	{
		Log(true, "the Emmissive Color that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	if (_line.size() < 3)
	{
		Log(true, "the Emmissive Color that is trying to be loaded is missing information");
		return;
	}
	Vector3f color = { std::stof(_line[0]),std::stof(_line[1]),std::stof(_line[2]) };
	m_materialMap[m_currentMaterial].emissiveColor = color;
}

void MtlParser::LoadNI(Vector<String> _line)
{
	if (_line[0] != "Ni") // check if its correct
	{
		Log(true, "the Index of Refraction that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	if (_line.size() < 1)
	{
		Log(true, "the index of Refraction that is trying to be loaded is missing information");
		return;
	}

	m_materialMap[m_currentMaterial].indexOfRefraction = std::stof(_line[0]);
}

void MtlParser::LoadD(Vector<String> _line)
{
	if (_line[0] != "d") // check if its correct
	{
		Log(true, "the dissolve that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	if (_line.size() < 1)
	{
		Log(true, "the dissolve that is trying to be loaded is missing information");
		return;
	}

	m_materialMap[m_currentMaterial].dissolve = std::stof(_line[0]);
}

void MtlParser::LoadIllum(Vector<String> _line)
{
	if (_line[0] != "illum") // check if its correct
	{
		Log(true, "the Illumination Model that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	if (_line.size() < 1)
	{
		Log(true, "the Illumination Model that is trying to be loaded is missing information");
		return;
	}

	m_materialMap[m_currentMaterial].illuminationModel = std::stof(_line[0]);
}

void MtlParser::LoadMap_KA(Vector<String> _line)
{
	if (_line[0] != "map_Ka") // check if its correct
	{
		Log(true, "the map ka that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	TextureMap map;
	map.type = map.KA;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);

}

void MtlParser::LoadMap_KD(Vector<String> _line)
{
	if (_line[0] != "map_Kd") // check if its correct
	{
		Log(true, "the map Kd that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	TextureMap map;
	map.type = map.KD;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);
}

void MtlParser::LoadMap_KS(Vector<String> _line)
{
	if (_line[0] != "map_Ks") // check if its correct
	{
		Log(true, "the map Ks that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	TextureMap map;
	map.type = map.KS;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);
}

void MtlParser::LoadMap_NS(Vector<String> _line)
{
	if (_line[0] != "map_Ns") // check if its correct
	{
		Log(true, "the map Ns that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	TextureMap map;
	map.type = map.NS;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);
}

void MtlParser::LoadMap_D(Vector<String> _line)
{
	if (_line[0] != "map_d") // check if its correct
	{
		Log(true, "the map d that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	TextureMap map;
	map.type = map.D;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);
}

void MtlParser::LoadMap_TR(Vector<String> _line)
{
	if (_line[0] != "map_Tr") // check if its correct
	{
		Log(true, "the map Tr that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); //remove index
	TextureMap map;
	map.type = map.TR;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);
}

void MtlParser::LoadMap_BUMP(Vector<String> _line)
{
	if (_line[0] != "map_bump" && _line[0] != "bump") // <- && et pas ||
	{
		Log(true, "the map bump that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin());
	TextureMap map;
	map.type = map.BUMP;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);
}

void MtlParser::LoadMap_DISP(Vector<String> _line)
{
	if (_line[0] != "map_disp")
	{
		Log(true, "the disp that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin());
	TextureMap map;
	map.type = map.DISP;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);
}

void MtlParser::LoadMap_DECAL(Vector<String> _line)
{
	if (_line[0] != "map_decal")
	{
		Log(true, "the decal that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin());
	TextureMap map;
	map.type = map.DECAL;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);
}

void MtlParser::LoadMap_REFL(Vector<String> _line)
{
	if (_line[0] != "map_refl")
	{
		Log(true, "the refl that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin());
	TextureMap map;
	map.type = map.REFL;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);
}

void MtlParser::LoadMap_KE(Vector<String> _line)
{
	if (_line[0] != "map_Ke")
	{
		Log(true, "the map Ke that is trying to be loaded is incorrect");
		return;
	}
	_line.erase(_line.begin()); // remove index
	TextureMap map;
	map.type = map.KE;
	map = LoadMapData(_line, map);
	m_materialMap[m_currentMaterial].texturemaps.push_back(map);
}

TextureMap MtlParser::LoadMapData(Vector<String> _line, TextureMap _textureMap)
{
	size_t index = 0;
	while (index < _line.size()) // <- fix boucle
	{
		String element = _line[index];
		if (element == "-o")
		{
			Vector3f offset = {std::stof(_line[index + 1]),std::stof(_line[index + 2]),std::stof(_line[index + 3]) };
			_textureMap.offset = offset;
			index += 4;
		}
		else if (element == "-s")
		{
			Vector3f scale = { std::stof(_line[index + 1]),std::stof(_line[index + 2]),std::stof(_line[index + 3]) };
			_textureMap.scale = scale;
		 index += 4;
		}
		else if (element == "-t")
		{
			Vector3f turbulence = { std::stof(_line[index + 1]),std::stof(_line[index + 2]),std::stof(_line[index + 3]) };
			_textureMap.turbulence = turbulence;
			index += 4;
		}
		else if (element == "-bm")
		{
			float bump = std::stof(_line[index + 1]);
			_textureMap.bumpMultiplier = bump;
			index += 2;
		}
		else if (element == "-mm")
		{
			Vector2f range = { std::stof(_line[index + 1]),std::stof(_line[index + 2]) };
			_textureMap.mm.min = range.x;
			_textureMap.mm.max = range.y;
			index += 3;
		}
		else if (element == "-texres")
		{
			float res = std::stof(_line[index + 1]);
			_textureMap.textureResolution = res;
			index += 2;
		}
		else if (element == "-clamp")
		{
			if (_line[index + 1] == "on" || _line[index + 1] == "1")
			{
				_textureMap.clamp = true;
			}
			else if (_line[index + 1] == "off" || _line[index + 1] == "0")
			{
				_textureMap.clamp = false;
			}
			else
			{
				Log(true, "Loading clamp its neither true or false ");
			}
			index += 2;
		}
		else if (element == "-blendu")
		{
			if (_line[index + 1] == "on" || _line[index + 1] == "1")
			{
				_textureMap.blendu = true;
			}
			else if (_line[index + 1] == "off" || _line[index + 1] == "0")
			{
				_textureMap.blendu = false;
			}
			else
			{
				Log(true, "Loading blend u its neither true or false ");
			}
			index += 2;
		}
		else if (element == "-blendv")
		{
			if (_line[index + 1] == "on" || _line[index + 1] == "1")
			{
				_textureMap.blendv = true;
			}
			else if (_line[index + 1] == "off" || _line[index + 1] == "0")
			{
				_textureMap.blendv = false;
			}
			else
			{
				Log(true, "Loading blend v its neither true or false ");
			}
			index += 2;
		}
		else if (element == "-imfchan")
		{
			_textureMap.imfchan = _line[index + 1][0];
			index += 2;
		}
		else if (element == "-type")
		{
			if (_line[index + 1] == "sphere")
			{
				_textureMap.reflection = _textureMap.SPHERE;
			}
			else if (_line[index + 1] == "cube_top")
			{
				_textureMap.reflection = _textureMap.CUBETOP;
			}
			else if (_line[index + 1] == "cube_bottom")
			{
				_textureMap.reflection = _textureMap.CUBEBOTTOM;
			}
			else if (_line[index + 1] == "cube_front")
			{
				_textureMap.reflection = _textureMap.CUBEFRONT;
			}
			else if (_line[index + 1] == "cube_back")
			{
				_textureMap.reflection = _textureMap.CUBEBACK;
			}
			else if (_line[index + 1] == "cube_left")
			{
				_textureMap.reflection = _textureMap.CUBELEFT;
			}
			else if (_line[index + 1] == "cube_right")
			{
				_textureMap.reflection = _textureMap.CUBERIGHT;
			}
			else
			{
				_textureMap.reflection = _textureMap.UNSPECIFIED;
			}
			index += 2;
		}
		else
		{
			String rawPath;
			for (size_t i = index; i < _line.size(); i++)
			{
				if (_line[i] == "")
					_line[i] = " ";
				rawPath += " " + _line[i];
			}
			if (!rawPath.empty())
				rawPath.erase(rawPath.begin());

			std::filesystem::path texPath(rawPath);
			if (texPath.is_relative() && !m_baseDirectory.empty())
				texPath = std::filesystem::path(m_baseDirectory) / texPath;

			_textureMap.path = texPath.lexically_normal().string();
			return _textureMap;
		}
	}
	return _textureMap;
}
