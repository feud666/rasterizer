// Parser.cpp - DONE (shared). Small recursive-descent JSON reader.
// Reads the whole file into memory once, builds a tiny JSON tree, then
// fills the Scene by key name, so key order and layout don't matter.
#include "Parser.h"
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>

namespace {

struct JValue {
    enum Type { NUL, BOOL, NUM, STR, ARR, OBJ } type;
    bool b;
    double num;
    std::string str;
    std::vector<JValue> arr;
    std::map<std::string, JValue> obj;
    JValue() : type(NUL), b(false), num(0) {}
};

[[noreturn]] void fail(const std::string &msg) {
    std::cerr << "JSON error: " << msg << "\n";
    std::exit(1);
}

class JsonReader {
public:
    explicit JsonReader(const std::string &text) : s(text.c_str()), end(text.c_str() + text.size()) {}

    JValue parseDocument() {
        JValue v;
        parseValue(v);
        skipWs();
        if (s != end) fail("trailing characters after document");
        return v;
    }

private:
    const char *s;
    const char *end;

    void skipWs() {
        while (s < end && (*s == ' ' || *s == '\n' || *s == '\r' || *s == '\t')) ++s;
    }

    void expect(char c) {
        skipWs();
        if (s >= end || *s != c) fail(std::string("expected '") + c + "'");
        ++s;
    }

    void parseValue(JValue &v) {
        skipWs();
        if (s >= end) fail("unexpected end of input");
        char c = *s;
        if (c == '{') parseObject(v);
        else if (c == '[') parseArray(v);
        else if (c == '"') { v.type = JValue::STR; parseString(v.str); }
        else if (c == 't' && end - s >= 4 && std::strncmp(s, "true", 4) == 0) { v.type = JValue::BOOL; v.b = true; s += 4; }
        else if (c == 'f' && end - s >= 5 && std::strncmp(s, "false", 5) == 0) { v.type = JValue::BOOL; v.b = false; s += 5; }
        else if (c == 'n' && end - s >= 4 && std::strncmp(s, "null", 4) == 0) { v.type = JValue::NUL; s += 4; }
        else parseNumber(v);
    }

    void parseObject(JValue &v) {
        v.type = JValue::OBJ;
        ++s;  // '{'
        skipWs();
        if (s < end && *s == '}') { ++s; return; }
        while (true) {
            skipWs();
            if (s >= end || *s != '"') fail("expected object key");
            std::string key;
            parseString(key);
            expect(':');
            parseValue(v.obj[key]);
            skipWs();
            if (s < end && *s == ',') { ++s; continue; }
            if (s < end && *s == '}') { ++s; return; }
            fail("expected ',' or '}' in object");
        }
    }

    void parseArray(JValue &v) {
        v.type = JValue::ARR;
        ++s;  // '['
        skipWs();
        if (s < end && *s == ']') { ++s; return; }
        while (true) {
            v.arr.push_back(JValue());
            parseValue(v.arr.back());
            skipWs();
            if (s < end && *s == ',') { ++s; continue; }
            if (s < end && *s == ']') { ++s; return; }
            fail("expected ',' or ']' in array");
        }
    }

    void parseString(std::string &out) {
        ++s;  // opening quote
        out.clear();
        while (s < end && *s != '"') {
            if (*s == '\\') {
                ++s;
                if (s >= end) break;
                switch (*s) {
                    case 'n': out += '\n'; break;
                    case 't': out += '\t'; break;
                    case 'r': out += '\r'; break;
                    case 'b': out += '\b'; break;
                    case 'f': out += '\f'; break;
                    case 'u': s += 4; out += '?'; break;  // not needed for this homework
                    default: out += *s; break;           // \" \\ \/
                }
                ++s;
            } else {
                out += *s++;
            }
        }
        if (s >= end) fail("unterminated string");
        ++s;  // closing quote
    }

    void parseNumber(JValue &v) {
        char *after = 0;
        double d = std::strtod(s, &after);
        if (after == s) fail("invalid value");
        s = after;
        v.type = JValue::NUM;
        v.num = d;
    }
};

const JValue &get(const JValue &obj, const char *key) {
    if (obj.type != JValue::OBJ) fail(std::string("expected object holding key \"") + key + "\"");
    std::map<std::string, JValue>::const_iterator it = obj.obj.find(key);
    if (it == obj.obj.end()) fail(std::string("missing key \"") + key + "\"");
    return it->second;
}

double num(const JValue &v) {
    if (v.type != JValue::NUM) fail("expected number");
    return v.num;
}

int integer(const JValue &v) { return (int)num(v); }

const std::string &str(const JValue &v) {
    if (v.type != JValue::STR) fail("expected string");
    return v.str;
}

const std::vector<JValue> &arr(const JValue &v) {
    if (v.type != JValue::ARR) fail("expected array");
    return v.arr;
}

Vec3 vec3(const JValue &v) {
    const std::vector<JValue> &a = arr(v);
    if (a.size() != 3) fail("expected array of 3 numbers");
    return Vec3(num(a[0]), num(a[1]), num(a[2]));
}

Color color(const JValue &v) {
    Vec3 c = vec3(v);
    return Color(c.x, c.y, c.z);
}

// Converts a 1-based id to a 0-based index and checks the range.
int toIndex(const JValue &v, size_t count, const char *what) {
    int id = integer(v);
    if (id < 1 || (size_t)id > count) {
        std::ostringstream os;
        os << what << " id " << id << " out of range 1.." << count;
        fail(os.str());
    }
    return id - 1;
}

}  // namespace

Scene parseScene(const std::string &path) {
    std::ifstream in(path.c_str(), std::ios::in | std::ios::binary);
    if (!in) {
        std::cerr << "Cannot open " << path << "\n";
        std::exit(1);
    }
    std::string text;
    in.seekg(0, std::ios::end);
    text.resize((size_t)in.tellg());
    in.seekg(0, std::ios::beg);
    in.read(&text[0], (std::streamsize)text.size());

    JValue root = JsonReader(text).parseDocument();
    Scene scene;

    scene.backgroundColor = color(get(root, "backgroundColor"));
    const JValue &cull = get(root, "culling_enabled");
    if (cull.type != JValue::BOOL) fail("culling_enabled must be true or false");
    scene.cullingEnabled = cull.b;

    const std::vector<JValue> &cams = arr(get(root, "cameras"));
    for (size_t i = 0; i < cams.size(); ++i) {
        const JValue &c = cams[i];
        Camera cam;
        cam.id = integer(get(c, "id"));
        const std::string &type = str(get(c, "type"));
        if (type == "perspective") cam.type = PERSPECTIVE;
        else if (type == "orthographic") cam.type = ORTHOGRAPHIC;
        else fail("unknown camera type \"" + type + "\"");
        cam.position = vec3(get(c, "position"));
        cam.gaze = vec3(get(c, "gaze"));
        cam.up = vec3(get(c, "up"));
        const JValue &ip = get(c, "imagePlane");
        cam.left = num(get(ip, "left"));
        cam.right = num(get(ip, "right"));
        cam.bottom = num(get(ip, "bottom"));
        cam.top = num(get(ip, "top"));
        cam.near = num(get(ip, "near"));
        cam.far = num(get(ip, "far"));
        cam.horRes = integer(get(ip, "horRes"));
        cam.verRes = integer(get(ip, "verRes"));
        cam.outputName = str(get(c, "outputName"));
        scene.cameras.push_back(cam);
    }

    const std::vector<JValue> &verts = arr(get(root, "vertices"));
    scene.vertices.reserve(verts.size());
    for (size_t i = 0; i < verts.size(); ++i) {
        Vertex v;
        v.position = vec3(get(verts[i], "position"));
        v.color = color(get(verts[i], "color"));
        scene.vertices.push_back(v);
    }

    const std::vector<JValue> &trs = arr(get(root, "translations"));
    for (size_t i = 0; i < trs.size(); ++i) {
        Translation t;
        t.value = vec3(get(trs[i], "value"));
        scene.translations.push_back(t);
    }

    const std::vector<JValue> &scs = arr(get(root, "scalings"));
    for (size_t i = 0; i < scs.size(); ++i) {
        Scaling sc;
        sc.value = vec3(get(scs[i], "value"));
        scene.scalings.push_back(sc);
    }

    const std::vector<JValue> &rots = arr(get(root, "rotations"));
    for (size_t i = 0; i < rots.size(); ++i) {
        Rotation r;
        r.angle = num(get(rots[i], "angle"));
        r.axis = vec3(get(rots[i], "axis"));
        scene.rotations.push_back(r);
    }

    const std::vector<JValue> &meshes = arr(get(root, "meshes"));
    for (size_t i = 0; i < meshes.size(); ++i) {
        Mesh m;
        m.id = integer(get(meshes[i], "id"));
        const std::vector<JValue> &tris = arr(get(meshes[i], "triangles"));
        m.triangles.reserve(tris.size());
        for (size_t t = 0; t < tris.size(); ++t) {
            const std::vector<JValue> &ids = arr(tris[t]);
            if (ids.size() != 3) fail("triangle must have 3 vertex ids");
            Triangle tri;
            for (int k = 0; k < 3; ++k) tri.v[k] = toIndex(ids[k], scene.vertices.size(), "vertex");
            m.triangles.push_back(tri);
        }
        scene.meshes.push_back(m);
    }

    const std::vector<JValue> &insts = arr(get(root, "instances"));
    for (size_t i = 0; i < insts.size(); ++i) {
        const JValue &jv = insts[i];
        Instance inst;
        inst.id = integer(get(jv, "id"));
        inst.meshIndex = toIndex(get(jv, "meshId"), scene.meshes.size(), "mesh");
        const std::string &mode = str(get(jv, "type"));
        if (mode == "wireframe") inst.mode = WIREFRAME;
        else if (mode == "solid") inst.mode = SOLID;
        else fail("unknown instance type \"" + mode + "\"");
        const std::vector<JValue> &tfs = arr(get(jv, "transformations"));
        for (size_t t = 0; t < tfs.size(); ++t) {
            TransformRef ref;
            const std::string &tt = str(get(tfs[t], "type"));
            if (tt == "translation") {
                ref.type = TRANSLATION;
                ref.index = toIndex(get(tfs[t], "id"), scene.translations.size(), "translation");
            } else if (tt == "scaling") {
                ref.type = SCALING;
                ref.index = toIndex(get(tfs[t], "id"), scene.scalings.size(), "scaling");
            } else if (tt == "rotation") {
                ref.type = ROTATION;
                ref.index = toIndex(get(tfs[t], "id"), scene.rotations.size(), "rotation");
            } else {
                fail("unknown transformation type \"" + tt + "\"");
            }
            inst.transformations.push_back(ref);
        }
        scene.instances.push_back(inst);
    }

    return scene;
}
