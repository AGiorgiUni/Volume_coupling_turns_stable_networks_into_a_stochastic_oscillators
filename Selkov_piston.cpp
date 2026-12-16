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

const char* filename = "Selk_800.bin";

void delete_file(const char* filename) {
    if (std::remove(filename) != 0) {
        std::perror("Error deleting file");
    }
}


std::vector<double> fn(double x1, double x2, double y1, double y2, double a, double b, double Vtot){
  double V1 = Vtot*(x1 + y1) / (x1 + x2 + y1 + y2);
  double V2 = Vtot*(x2 + y2) / (x1 + x2 + y1 + y2);

  //double V1 = Vtot*(x1 ) / (x1 + x2 );
  //double V2 = Vtot*(x2) / (x1 + x2);

  // std::cout << V1 << "  " << V2 << std::endl;
  //V1 = Vtot;
  //V2 = Vtot;


  vector<double> pval = vector<double>(8,0);
  
  pval[0] = x1;
  pval[1] = a*y1;
  pval[2] = 1 / (V1*V1) *x1*x1*y1;
  pval[3] = b*V1;
  pval[4] = x2;
  pval[5] = a*y2;
  pval[6] = 1 / (V2*V2) *x2*x2*y2;
  pval[7] = b*V2;
  return pval;
}


int single_run(){
  random_device rd;
  mt19937 gen(rd());
  uniform_real_distribution<> distrib(0, 1);

  double a = .15;
  double b = 1.1;
  double Vtot = 800;

  double RealTime = 0;


  double x01 = a*0.3*Vtot ;
  double x02 = b*0.3*Vtot ;

  double x11 = a*0.8*Vtot ;
  double x12 = b*0.8*Vtot ;



  int max_step = 10000000;
  vector<double> X01 = vector<double>(max_step,0);
  vector<double> X02 = vector<double>(max_step,0);
  vector<double> X11 = vector<double>(max_step,0);
  vector<double> X12 = vector<double>(max_step,0);
  vector<double> V0 = vector<double>(max_step,0);
  vector<double> V1 = vector<double>(max_step,0);
  vector<double> RT = vector<double>(max_step,0);



  int idx = 0;
  int idx_vec = 0;



  vector<double> dt = vector<double>(8,0);

  // std::cout << v0 << "  "<< v1 << std::endl;
  double tau = 0;

  for (int i =0; i < max_step*100; i++){
     vector<double> RES = fn(x01, x11, x02, x12, a, b, Vtot);

     double total_rate = RES[0] + RES[1] + RES[2] + RES[3] + RES[4] + RES[5] + RES[6] + RES[7];
     for (int j = 0; j < 8; j++){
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
     for (int j = 0; j <8; j++){
       sum = sum + RES[j];
       // std::cout << sum << "   " << prob << std::endl;
       if (sum > prob){
         max_iter = j;
         break;
       }
     }
     if (max_iter == 0){
       x01 -= 1;
     }
     else if (max_iter == 1){
       x01 += 1;
       x02 -= 1;
     }
     else if (max_iter == 2){
       x01 += 1;
       x02 -= 1;
     }
     else if (max_iter == 3){
       x02 += 1;
     }

     else if (max_iter == 4){
       x11 -= 1;
     }
     else if (max_iter == 5){
       x11 += 1;
       x12 -= 1;
     }
     else if (max_iter == 6){
       x11 += 1;
       x12 -= 1;
     }
     else if (max_iter == 7){
       x12 += 1;
     }
     // RealTime += dt[max_iter];
     RealTime += tau;

     if (idx%100 == 0){
       X01[idx_vec] = x01;
       X02[idx_vec] = x02;
       X11[idx_vec] = x11;
       X12[idx_vec] = x12;
       V0[idx_vec] = (x01 + x02) / (x01 + x11 + x02 + x12);
       V1[idx_vec] = (x11 + x12) / (x01 + x11 + x02 + x12);
       RT[idx_vec] = RealTime;
       idx_vec += 1;
     }
    idx += 1;
  
  }
  // delete_file("peaks.bin");
  // std::ofstream outPeak("peaks.bin", std::ios::binary | std::ios::app);
  // std::vector<int> peakInds = findPeaks(X1, 200, 100);
  // outPeak.write(reinterpret_cast<const char*>(peakInds.data()), peakInds.size() * sizeof(int));
  // outPeak.close();

  // delete_file("scatter_gil_500.bin");
  // delete_file("Canard_gil_5000.bin");
  // std::ofstream outFile("scatter_gil_500.bin", std::ios::binary | std::ios::app);
  std::ofstream outFile(filename, std::ios::binary | std::ios::app);
  outFile.write(reinterpret_cast<const char*>(X01.data()), X01.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(X02.data()), X02.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(X11.data()), X11.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(X12.data()), X12.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(V0.data()), V0.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(RT.data()), RT.size() * sizeof(double));
  outFile.close();

  return 1;

}




int main(){

  int res = single_run();

  return 0;

}
