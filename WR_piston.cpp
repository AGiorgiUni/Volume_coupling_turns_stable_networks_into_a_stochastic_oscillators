#include <iostream>
#include <math.h>
#include <time.h>
#include <vector>
#include <random>
#include <algorithm>
#include <fstream>
#include <cmath>
#include <set>
#include <utility>
#include <cstdio>
using namespace std;

const char* filename = "WR_900.bin";

void delete_file(const char* filename) {
    if (std::remove(filename) != 0) {
        std::perror("Error deleting file");
    }
  }


std::vector<double> fn(double x1, double x2, double y1, double y2, double z1, double z2, double k1, double km1, double k2, double km2, double k3, double km3, double k4, double km4, double k5, double km5, double Vtot){
  double V1 = Vtot*(x1 + y1 + z1) / (x1 + x2 + y1 + y2 +z1 + z2);
  double V2 = Vtot*(x2 + y2 + z2) / (x1 + x2 + y1 + y2+z1 + z2);

  vector<double> pval = vector<double>(20,0);
  
  pval[0] = k1*x1;
  pval[1] = km1*x1*(x1-1)/V1;
  pval[2] = k2*x1*y1/V1;
  pval[3] = km2*y1*(y1-1)/V1;
  pval[4] = k3*y1;
  pval[5] = km3*V1;
  pval[6] = k4*x1*z1/V1;
  pval[7] = km4*V1;
  pval[8] = k5*z1;
  pval[9] = km5*z1*(z1-1)/V1;

  pval[10] = k1*x2;
  pval[11] = km1*x2*(x2-1)/V2;
  pval[12] = k2*x2*y2/V2;
  pval[13] = km2*y2*(y2-1)/V2;
  pval[14] = k3*y2;
  pval[15] = km3*V2;
  pval[16] = k4*x2*z2/V2;
  pval[17] = km4*V2;
  pval[18] = k5*z2;
  pval[19] = km5*z2*(z2-1)/V2;


  return pval;
}


int single_run(){
  random_device rd;
  mt19937 gen(rd());
  uniform_real_distribution<> distrib(0, 1);

  //double k1=30.;
  double k1=30.;
  double km1=0.25; 
  //double k2=1.; 
  double k2=1.5; 
  double km2=1e-4; 
  double k3=10.;
  double km3=1e-3;
  double k4=1.0;
  double km4=1e-1;
  //double k5=14.;
  double k5=12;
  double km5=0.5;

  
  double Vtot = 900;
  double Veff = Vtot/2;

  double RealTime = 0;
  double x1, x2, y1, y2, z1, z2;
  x1 = x2 = round(10.0*Veff);
  y1 = y2 = round(21.5*Veff);   // k5=13; per k5=15 usa 20.0*Veff
  z1 = z2 = round(6.0*Veff); 
  //x1 = 6;
  //x2 = 2;
  //y1 = 20;
  //y2 = 10;
  //z1 = 5;
  //z2 = 1;

  // double v0 = .1;
  // double v1 = .9;


  int max_step = 10000000;
  vector<double> X1 = vector<double>(max_step,0);
  vector<double> X2 = vector<double>(max_step,0);
  vector<double> Y1 = vector<double>(max_step,0);
  vector<double> Y2 = vector<double>(max_step,0);
  vector<double> Z1 = vector<double>(max_step,0);
  vector<double> Z2 = vector<double>(max_step,0);
  vector<double> V0 = vector<double>(max_step,0);
  vector<double> RT = vector<double>(max_step,0);



  int idx = 0;
  int idx_vec = 0;




  vector<double> dt = vector<double>(12,0);

  // std::cout << v0 << "  "<< v1 << std::endl;
  double tau = 0;

  for (int i =0; i < max_step*100; i++){
     vector<double> RES = fn(x1, x2, y1, y2,z1,z2, k1, km1, k2, km2, k3, km3, k4, km4, k5, km5, Vtot);

     double total_rate = RES[0] + RES[1] + RES[2] + RES[3] + RES[4] + RES[5] + RES[6] + RES[7] + RES[8] + RES[9] + RES[10] + RES[11] + RES[12] + RES[13] + RES[14] + RES[15] + RES[16] + RES[17] + RES[18] + RES[19];
     for (int j = 0; j < 20; j++){
       RES[j] = RES[j] / total_rate;
       // std::cout << RES[j] << std::endl;
     }
     //   dt[j] = 1/RES[j] * log(1/distrib(gen));
     //   std::cout << dt[j] << std::endl;
     // }
     // std::cout << "_______________________" << std::endl;
     tau = -log(distrib(gen)) / total_rate;
     // std::cout << tau << std::endl;
     int max_iter = 0;
     double sum = 0;
     double prob = distrib(gen);
     for (int j = 0; j <20; j++){
       sum = sum + RES[j];
       // std::cout << sum << "   " << prob << std::endl;
       if (sum > prob){
         max_iter = j;
         break;
       }
     }
     if (max_iter == 0){
       x1 += 1;
     }
     else if (max_iter == 1){
       x1 -= 1;
     }
     else if (max_iter == 2){
      x1 -= 1; 
      y1 += 1;
     }
     else if (max_iter == 3){
       x1 += 1; 
      y1 -= 1;
     }

     else if (max_iter == 4){
      y1-= 1;
     }
     else if (max_iter == 5){
       y1+= 1;
     }
     else if (max_iter == 6){
       x1 -= 1;
       z1 -= 1;
     }
     else if (max_iter == 7){
       x1 += 1;
       z1 += 1;
     }
     else if (max_iter == 8){
       z1 += 1;
     }
     else if (max_iter == 9){
       z1 -= 1;
     }

     if (max_iter == 10){
       x2 += 1;
     }
     else if (max_iter == 11){
       x2 -= 1;
     }
     else if (max_iter == 12){
      x2 -= 1; 
      y2 += 1;
     }
     else if (max_iter == 13){
       x2 += 1; 
       y2 -= 1;
     }

     else if (max_iter == 14){
      y2-= 1;
     }
     else if (max_iter == 15){
       y2+= 1;
     }
     else if (max_iter == 16){
       x2 -= 1;
       z2 -= 1;
     }
     else if (max_iter == 17){
       x2 += 1;
       z2 += 1;
     }
     else if (max_iter == 18){
       z2 += 1;
     }
     else if (max_iter == 19){
       z2 -= 1;
     }
     // RealTime += dt[max_iter];
     RealTime += tau;

     if (idx%100 == 0){
       X1[idx_vec] = x1;
       Y1[idx_vec] = y1;
       Z1[idx_vec] = z1;
       X2[idx_vec] = x2;
       Y2[idx_vec] = y2;
       Z2[idx_vec] = z2;
       V0[idx_vec] = (x1 + y1 + z1) / (x1 + y1 + z1+ z2 + x2 + y2);
       RT[idx_vec] = RealTime;
       idx_vec += 1;
     }
    idx += 1;
  
  }

  std::ofstream outFile(filename, std::ios::binary | std::ios::app);
  outFile.write(reinterpret_cast<const char*>(X1.data()), X1.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(X2.data()), X2.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(Y1.data()), Y1.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(Y2.data()), Y2.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(Z1.data()), Z1.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(Z2.data()), Z2.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(V0.data()), V0.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(RT.data()), RT.size() * sizeof(double));
  outFile.close();

  return 1;

}




int main(){

  int res = single_run();

  return 0;

}
