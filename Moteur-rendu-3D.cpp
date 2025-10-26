#include <iostream>
#include <vector>
#include <memory>
#include <cmath>

struct Vec3 {
    float x, y, z;
    
    Vec3(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
    
    Vec3 operator+(const Vec3& other) const { return Vec3(x + other.x, y + other.y, z + other.z); }
    Vec3 operator*(float scalar) const { return Vec3(x * scalar, y * scalar, z * scalar); }
    Vec3 operator/(float scalar) const { return Vec3(x / scalar, y / scalar, z / scalar); }
    
    float dot(const Vec3& other) const { return x * other.x + y * other.y + z * other.z; }
    
    Vec3 normalize() const {
        float len = std::sqrt(x*x + y*y + z*z);
        return len > 0 ? Vec3(x/len, y/len, z/len) : Vec3(0,0,0);
    }
    
    float distance(const Vec3& other) const {
        Vec3 diff = *this - other;
        return std::sqrt(diff.dot(diff));
    }
    
    Vec3 operator-(const Vec3& other) const { return Vec3(x - other.x, y - other.y, z - other.z); }
};

class Lumiere {
public:
    virtual Vec3 intensite(const Vec3& position) const = 0;
    virtual ~Lumiere() = default;
};

class LumiereDirectionnelle : public Lumiere {
private:
    Vec3 direction;
    Vec3 couleur;
public:
    LumiereDirectionnelle(const Vec3& dir, const Vec3& col) : direction(dir.normalize()), couleur(col) {}
    
    Vec3 intensite(const Vec3& position) const override {
        return couleur;
    }
};

class LumierePonctuelle : public Lumiere {
private:
    Vec3 position;
    Vec3 couleur;
    float attenuation;
public:
    LumierePonctuelle(const Vec3& pos, const Vec3& col, float att) : position(pos), couleur(col), attenuation(att) {}
    
    Vec3 intensite(const Vec3& point) const override {
        float dist = position.distance(point);
        if (dist == 0) return couleur;
        float att = 1.0f / (1.0f + attenuation * dist * dist);
        return couleur * att;
    }
};

class LumiereSpot : public Lumiere {
private:
    Vec3 position;
    Vec3 direction;
    Vec3 couleur;
    float angleOuverture;
public:
    LumiereSpot(const Vec3& pos, const Vec3& dir, const Vec3& col, float angle) 
        : position(pos), direction(dir.normalize()), couleur(col), angleOuverture(std::cos(angle)) {}
    
    Vec3 intensite(const Vec3& point) const override {
        Vec3 toPoint = (point - position).normalize();
        float cosAngle = direction.dot(toPoint);
        if (cosAngle < angleOuverture) return Vec3(0,0,0);
        
        float dist = position.distance(point);
        float att = 1.0f / (dist * dist);
        return couleur * att * (cosAngle - angleOuverture) / (1.0f - angleOuverture);
    }
};

Vec3 calculerEclairage(const Vec3& point, const std::vector<std::unique_ptr<Lumiere>>& lumieres) {
    Vec3 total(0, 0, 0);
    for (const auto& lumiere : lumieres) {
        total = total + lumiere->intensite(point);
    }
    return total;
}

int main() {
    std::vector<std::unique_ptr<Lumiere>> lumieres;
    
    lumieres.push_back(std::make_unique<LumiereDirectionnelle>(Vec3(0, -1, 0), Vec3(1, 1, 1)));
    lumieres.push_back(std::make_unique<LumierePonctuelle>(Vec3(0, 5, 0), Vec3(1, 0, 0), 0.1f));
    lumieres.push_back(std::make_unique<LumiereSpot>(Vec3(0, 0, 5), Vec3(0, 0, -1), Vec3(0, 1, 0), 0.5f));
    
    std::vector<Vec3> points = {
        Vec3(0, 0, 0),
        Vec3(1, 0, 0),
        Vec3(0, 1, 0),
        Vec3(0, 0, 1)
    };
    
    for (const auto& point : points) {
        Vec3 eclairage = calculerEclairage(point, lumieres);
        std::cout << "Eclairage en (" << point.x << ", " << point.y << ", " << point.z << ") : "
                  << "R=" << eclairage.x << ", G=" << eclairage.y << ", B=" << eclairage.z << std::endl;
    }
    
    return 0;
}
