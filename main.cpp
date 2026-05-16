#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstring>
#include <fstream>

using namespace std;

struct NuocDi {
    int x1, y1, x2, y2, diem;// thiết lập tọa độ
};

// --- 1. LỚP BÀN CỜ (DỮ LIỆU & QUY TẮC) ---
class BanCo {
public:
    int o[5][5];

    void datLai() {
        int goc[5][5] = {{-1,-1,-1,-1,-1},{-1,0,0,0,-1},{1,0,0,0,-1},{1,0,0,0,1},{1,1,1,1,1}};
        memcpy(o, goc, sizeof(o)); //tạo bàn cờ
    }

    bool laTrongBan(int x, int y) { return x >= 0 && x < 5 && y >= 0 && y < 5; }// kiểm tra tính hợp lệ của nước đi

    // Luật Gánh
    void thucHienGanh(int x, int y, int phe) {
        int dx[] = {1, 0, 1, 1}, dy[] = {0, 1, 1, -1}; //kiểm tra dọc,ngang,2 đường chéo => 4 đường
        for (int i = 0; i < 4; i++) {
            int x1 = x + dx[i], y1 = y + dy[i], x2 = x - dx[i], y2 = y - dy[i];
            if (laTrongBan(x1, y1) && laTrongBan(x2, y2)) {
                if (o[x1][y1] == -phe && o[x2][y2] == -phe) { //-phe là quân địch
                    o[x1][y1] = phe; o[x2][y2] = phe; // biến phe địch thành phe mình nếu gánh đc
                }
            }
        }
    }

    // Luật Chẹt (Kiểm tra đường thở bằng đệ quy)
    bool coDuongTho(int x, int y, int phe, bool visited[5][5]) {
        visited[x][y] = true;
        int dx[] = {-1, 1, 0, 0, -1, -1, 1, 1}, dy[] = {0, 0, -1, 1, -1, 1, -1, 1};// tạo ra 8 hướng
        int kMax = ((x + y) % 2 == 0) ? 8 : 4;//ô chẵn mới có 8 hướng,ổ lẻ thì có 4 hướng

        for (int i = 0; i < kMax; i++) {
            int nx = x + dx[i], ny = y + dy[i];
            if (laTrongBan(nx, ny)) {
                if (o[nx][ny] == 0) return true; // Có ô trống cạnh bên => Sống
                if (o[nx][ny] == phe && !visited[nx][ny]) { // Kiểm tra qua đồng đội
                    if (coDuongTho(nx, ny, phe, visited)) return true;//nếu quân đồng minh ở gần có đường sống thì sống
                }
            }
        }
        return false;// sai thì chết
    }

    void thucHienChet(int pheVuaDi) {
        int pheDich = -pheVuaDi;
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (o[i][j] == pheDich) {
                    bool visited[5][5] = {false};//reset bàn cờ về false để kiểm tra lại mỗi bước đi còn đường thở không
                    if (!coDuongTho(i, j, pheDich, visited)) {// nếu phe địch của hàm này bằng false
                        o[i][j] = pheVuaDi; // Bị vây chết => Đổi màu
                    }
                }
            }
        }
    }

    int demSoQuan(int phe) { //đếm số quân đã thu phục;
        int count = 0;
        for(int i=0; i<5; i++) for(int j=0; j<5; j++) if(o[i][j] == phe) count++;
        return count;
    }
};

// --- 2. LỚP BỘ NÃO AI (CHIẾN THUẬT) ---
class BoNaoAI {
public:
    int dx[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int dy[8] = {0, 0, -1, 1, -1, 1, -1, 1};

    int danhGia(BanCo &bc, int phe, int loai) {
        int diem = 0;
        int pheDich = -phe;
        // 1. Tấn công: Ưu tiên ăn quân (cả Gánh lẫn Chẹt)
        if (loai == 1) return bc.demSoQuan(phe) * 10; //cứ 1 quân đồng minh được tăng 10đ

        // 2. Phòng thủ: Ưu tiên các quân đứng cạnh nhau để bảo vệ
        if (loai == 2) {
            for (int i=0; i<5; i++) for (int j=0; j<5; j++) {
                if (bc.o[i][j] == phe) {// nếu AI thấy quân của nó
                    for(int k=0; k<8; k++) {
                        int ni = i+dx[k], nj = j+dy[k];//vị trí đồng đội khác của nó
                        if(bc.laTrongBan(ni, nj) && bc.o[ni][nj] == phe) //trong bàn cờ và nó cũng là đồng đội với AI
                        diem += 5; //điểm mỗi quân đồng đội ở gần +5
                    }
                }
            }
            return diem;
        }

        // 3. Vi thế: Giữ trung tâm bàn cờ
        if (loai == 3) return (bc.o[2][2] == phe) ? 1000 : 0; //kiểm tra vị trí vàng(vị trí chiếm tâm);

        if (loai == 5) {
            // Loại 5 sử dụng biến phe động để tính toán đúng cho cả 2 phía
            int diemTanCong = bc.demSoQuan(phe) * 20; // Trọng số tấn công cao hơn một chút

            int diemPhongThu = 0;
            for (int i=0; i<5; i++) for (int j=0; j<5; j++) {
                if (bc.o[i][j] == phe) {
                    for(int k=0; k<8; k++) {
                        int ni = i+dx[k], nj = j+dy[k];
                        if(bc.laTrongBan(ni, nj) && bc.o[ni][nj] == phe) diemPhongThu += 5;
                    }
                }
            }

            int diemViThe = (bc.o[2][2] == phe) ? 500 : 0; // Ưu tiên giữ tâm nhưng không quá cực đoan như loại 3

            return diemTanCong + diemPhongThu + diemViThe;
        }
        return 0; //kết thúc câu lệnh
    }

    NuocDi chonNuocDi(BanCo bc, int phe, int loai) { //lưu ô nước đi hợp lệ mà quân ta có thể đi được
        vector<NuocDi> ds; //chứa 1 mảng chứa kiểu struct NuocDi
        for (int i=0; i<5; i++) for (int j=0; j<5; j++) {
            if (bc.o[i][j] == phe) {
                int kMax = ((i + j) % 2 == 0) ? 8 : 4;// có phải ô chẵn hay ô lẻ để kiểm tra nó còn ô kế ở 8 hướng hay 4 hướng
                for (int k=0; k<kMax; k++) {
                    int ni = i+dx[k], nj = j+dy[k];
                    if (bc.laTrongBan(ni, nj) && bc.o[ni][nj] == 0)//ô có nằm trong bàn cờ và còn trống ko
                        ds.push_back({i, j, ni, nj, 0});// cho vào mảng nước đi được(vị trí ban đầu,vị trí có thể đi tiếp)
                }
            }
        }
        if (ds.empty()) return {-1, -1, -1, -1, 0};//nước đi rác nếu ko còn j đi được
        if (loai == 4){
            return ds[rand() % ds.size()];

        }// nước đi random;

        for (auto &n : ds) {
            BanCo giaLap = bc;// tạo 1 bàn cờ mô phỏng bàn cờ hiện tại
            giaLap.o[n.x1][n.y1] = 0; giaLap.o[n.x2][n.y2] = phe;//với mỗi ô hợp lệ đi được,kiểm tra nếu chọn ô mới đi là (x2,y2) thì nó tại ô đó sẽ có giá trị bằng phe hiện tại và biến ô ban đầu thành 0;
            giaLap.thucHienGanh(n.x2, n.y2, phe);//thực hiện bước gánh cho ô mới
            giaLap.thucHienChet(phe);//kiểm tra chẹt
            n.diem = danhGia(giaLap, phe, loai);// Đã truyền thêm phe vào đây
        }
        random_shuffle(ds.begin(), ds.end());//sắp xếp ngẫu nhiên các nước đi để các nước đi có số điểm bằng nhau ko được xếp theo thứ tự ban đầu
        sort(ds.begin(), ds.end(), [](NuocDi a, NuocDi b){ return a.diem > b.diem; });//sắp xếp mảng ds các nước đi có điểm số cao nhất đến thấp nhất
        return ds[0];//trả về nước đi có điểm số cao nhất để thực hiện việc đi quân
    }
};

// --- 3. LỚP HỆ THỐNG (GIẢ LẬP) ---
class HeThongGiaLap {
public:
    string chayMota(int loaiAI, string tenAI, int soTran) {
        int thang = 0, thua = 0, hoa = 0;
        BanCo bc; BoNaoAI ai;

        for (int t = 0; t < soTran; t++) {
            bc.datLai();
            int luot = (t % 2 == 0) ? 1 : -1;
            int buoc = 0;
            while (buoc++ < 100) {
                // Phe 1 sẽ luôn dùng chiến thuật 5, phe còn lại dùng loaiAI để so sánh
                NuocDi n = ai.chonNuocDi(bc, luot, (luot == 1 ? 4 : loaiAI));
                if (n.x1 == -1) break;
                bc.o[n.x1][n.y1] = 0; bc.o[n.x2][n.y2] = luot;
                bc.thucHienGanh(n.x2, n.y2, luot);
                bc.thucHienChet(luot);
                if (bc.demSoQuan(-luot) == 0) break;
                luot = -luot;
            }
            int p1 = bc.demSoQuan(1), p2 = bc.demSoQuan(-1);
            if (p1 > p2) thang++; else if (p2 > p1) thua++; else hoa++;
        }
        printf("| %-15s | %5d | %5d | %5d | %15.2f%% |\n",
               tenAI.c_str(), thang, thua, hoa, (float)thang/soTran*100);

        return tenAI + "," + to_string(thang) + "," + to_string(thua) + "," + to_string(hoa);
    }
};

int main() {
    srand(time(NULL));
    HeThongGiaLap sim;
    ofstream outFile("ket_qua_ai.csv");
    if (!outFile.is_open()) return 1;
    outFile << "ChienThuat,Thang,Thua,Hoa" << endl;
    cout << "--- DANG CHAY MO PHONG THAT ---" << endl;
    cout << "| Chien thuat AI  | Thang | Thua  | Hoa   | % Random Thang |" << endl;
    cout << "|-----------------|-------|-------|-------|----------------|" << endl;
    outFile << sim.chayMota(1, "Tan Cong", 3000) << endl;
    outFile << sim.chayMota(2, "Phong Thu", 3000) << endl;
    outFile << sim.chayMota(3, "Vi The", 3000) << endl;
    outFile << sim.chayMota(4, "Ngau Nhien", 1000) << endl;

    outFile.close();
    cout << "------------------------------------------" << endl;
    cout << "XONG! Du lieu THAT da duoc luu vao ket_qua_ai.csv" << endl;

    return 0;
}
