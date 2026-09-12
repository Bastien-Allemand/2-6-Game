#include "Utils.h"
#include "pch.h"

#include "delaunay.hpp"


Vector<Vector2f> ProjectToPlane(Vector<Vector3f> const& _points)
{

    Vector3f centroid = { 0, 0, 0 };
    for (Vector3f p : _points)
        centroid = centroid + p;
    centroid = centroid / float(_points.size());

    Vector3f xAxis = Normalize((_points[1] - _points[0]));
    Vector3f temp = Normalize((_points[2] - _points[0]));

    Vector3f zAxis = Normalize(Cross(xAxis,temp));
    Vector3f yAxis = Normalize(Cross(zAxis,xAxis));

    Vector<Vector2f> projected;
    for (Vector3f p : _points)
    {
        Vector3f local = p - centroid;
        float x = Dot(local,xAxis);
        float y = Dot(local,yAxis);
        projected.push_back({ x, y });
    }

    return projected;
}

Vector<uint32> Triangulate(Vector<Vector2f> const& _pos)
{
    Vector<uint32> indices;
    Tessellator meshIndices(_pos);

    for (Triangle tri : meshIndices.GetTriangles())
    {
        indices.push_back(tri.a_);
        indices.push_back(tri.b_);
        indices.push_back(tri.c_);
    }

    return indices;
}

Vector<String> SplitString(String const& _toSplit, char _separator)
{
    Vector<String> result;
    String currentSegment;

    for (uint32 i = 0; i < _toSplit.size(); i++)
    {
        if (_toSplit[i] != _separator)
        {
            if (_toSplit[i] == '\n' || _toSplit[i] == '\r')
                continue;
            currentSegment += _toSplit[i];
        }
        else
        {
            result.push_back(currentSegment);
            currentSegment.clear();
        }

    }

    result.push_back(currentSegment);
    return result;
}

Vector<String> SplitString(String const& _toSplit)
{
    String currentline;
    Vector<String> result;
    for (char i : _toSplit)
    {
        if (i == ' ' || i == '  ')
        {
            result.push_back(currentline);
            currentline.clear();
        }
        else if(i == '\n' || i == '\r')
            return result;
        else
            currentline += i;
    }
    if (currentline.size() > 0)
    {
        result.push_back(currentline);
    }
    return result;
}

Vector<String> EmptyRemover(Vector<String> _vect)
{
    Vector<String> emptyDel;

    for (uint64 i = 0; i < _vect.size(); i++)
        if (_vect[i].empty() == false)
            emptyDel.push_back(_vect[i]);
    return emptyDel;
}

bool IsStringANumber(String _check)
{
    size_t full;
    std::stod(_check, &full);
    return full == _check.size();
}