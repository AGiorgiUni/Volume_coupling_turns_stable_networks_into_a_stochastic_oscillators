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

const char* filename = "NH_800_stable.bin";

void delete_file(const char* filename) {
    if (std::remove(filename) != 0) {
        std::perror("Error deleting file");
    }
  }


std::vector<double> fn(double x1, double x2, double y1, double y2, double a, double b, double c, double d,double Vtot){
  double V1 = Vtot*(x1 + y1 ) / (x1 + x2 + y1 + y2);
  double V2 = Vtot*(x2 + y2 ) / (x1 + x2 + y1 + y2);

  if (V1 < Vtot*0.05){
    V1 = Vtot*0.05;
    V2 = Vtot - V1;
  }
  if (V2 < Vtot*0.05){
    V2 = Vtot*0.05;
    V1 = Vtot - V2;
  }

  vector<double> pval = vector<double>(10,0);
  
  pval[0] = a*V1;
  pval[1] = b*V1;
  pval[2] = c*x1;
  pval[3] = c*y1;
  pval[4] = d*x1*x1*y1/(V1*V1);

  pval[5] = a*V2;
  pval[6] = b*V2;
  pval[7] = c*x2;
  pval[8] = c*y2;
  pval[9] = d*x2*x2*y2/(V2*V2);

  return pval;
}


int single_run(){
  random_device rd;
  mt19937 gen(rd());
  uniform_real_distribution<> distrib(0, 1);

  
  double Vtot = 800;
  double Veff = Vtot/2;

  double RealTime = 0;
  double x1, x2, y1, y2;
  x1 = x2 = round(0.3*Veff);
  y1 = y2 = round(0.5*Veff);   
  


  int max_step = 10000000;
  vector<double> X1 = vector<double>(max_step,0);
  vector<double> X2 = vector<double>(max_step,0);
  vector<double> Y1 = vector<double>(max_step,0);
  vector<double> Y2 = vector<double>(max_step,0);
  vector<double> V0 = vector<double>(max_step,0);
  vector<double> RT = vector<double>(max_step,0);



  int idx = 0;
  int idx_vec = 0;




  vector<double> dt = vector<double>(10,0);

  // std::cout << v0 << "  "<< v1 << std::endl;
  double tau = 0;

  for (int i =0; i < max_step*100; i++){
     vector<double> RES = fn(x1, x2, y1, y2, a, b, c, d, Vtot);

     double total_rate = RES[0] + RES[1] + RES[2] + RES[3] + RES[4] + RES[5] + RES[6] + RES[7] + RES[8] + RES[9] ;
     for (int j = 0; j < 10; j++){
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
     for (int j = 0; j <10; j++){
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
       y1 += 1;
     }
     else if (max_iter == 2){
      x1 -= 1;
     }
     else if (max_iter == 3){
       y1 -= 1;
     }

     else if (max_iter == 4){
      y1+= 1;
      x1-= 1;
     }
     if (max_iter == 5){
       x2 += 1;
     }
     else if (max_iter == 6){
       y2 += 1;
     }
     else if (max_iter == 7){
       x2 -= 1;
     }
     else if (max_iter == 8){
       y2 -= 1;
     }

     else if (max_iter == 9){
      y2+= 1;
      x2-= 1;
     }
     // RealTime += dt[max_iter];
     RealTime += tau;

     if (idx%100 == 0){
       X1[idx_vec] = x1;
       Y1[idx_vec] = y1;
       X2[idx_vec] = x2;
       Y2[idx_vec] = y2;
       V0[idx_vec] = (x1 + y1) / (x1 + y1 + x2 + y2);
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
  outFile.write(reinterpret_cast<const char*>(V0.data()), V0.size() * sizeof(double));
  outFile.write(reinterpret_cast<const char*>(RT.data()), RT.size() * sizeof(double));
  outFile.close();

  return 1;

}




int main(){

  int res = single_run();

  return 0;

}
