#include <stdio.h>
#include <conio.h>
#include <dos.h>
#include <stdlib.h>
#include <math.h>

void display_menu();
void risk_assessor();
void bidder_selector();
void maturity_identifier();
void help();
void about();
int max(int x, int y);
void bidders_entry();
void decision();


float annual_demand;
float order_cost;
float holding_cost;
float ooq;
float eoq[10];
float r1,r2;
int feasible_offers[10];
int numberofselectedbidders;


typedef struct
{
	float price_rate;
	float qty;
	float price_break;
}offers;

int compute_feasibility(offers bidders_offer);

void main()
{
	display_menu();
}
void display_menu()
{
	int choice;
	clrscr();
	gotoxy(10,10);printf("[1]. Risk Assessment");
	gotoxy(10,11);printf("[2]. Bidder Selection");
	gotoxy(10,12);printf("[3]. Maturity Identification");
	gotoxy(10,13);printf("---------------------------");
	gotoxy(10,14);printf("[4]. Help");
	gotoxy(10,15);printf("---------------------------");
	gotoxy(10,16);printf("[5]. About");
	gotoxy(10,17);printf("---------------------------");
	gotoxy(10,18);printf("[6]. Exit");
	gotoxy(10,20);printf("Enter Choice [1-5]: ");
	scanf("%d",&choice);
	switch(choice)
	{
		case 1:risk_assessor();break;
		case 2:bidder_selector();break;
		case 3:maturity_identifier();break;
		case 4:help();break;
		case 5:about();break;
		case 6:exit(0);break;
		default:printf("Wrong input...");delay(100);display_menu();break;
	}
}

void risk_assessor()
{
       //variables
       float fmcdm[50][50];
       float normalized[50][50];
       float fprimex[50];
       int row,col;
       int maxval,n,index;
       float tmin,tmax;
       float opt_val;
       float sum;
       float avg;
       int matrix[15][15];
       int i,j;

       // input matrix
       clrscr();
       printf("RISK ASSESSMENT MODULE");
       printf("\n");
       printf("Risk attributes: \n");
       printf(" RELY - Required product or service relibality\n");
       printf(" DURN - Required product volume or service duration\n");
       printf(" CPLX - Product or service complexity\n");
       printf(" CPIS - Product complementary infrastructure\n");
       printf(" CADP - Customer Skills, knowhow and adaptability\n");
       printf(" SCAP - Service providers or consultants or bidders capability\n");
       printf(" WSZE - Workforce size\n");
       printf(" WSKL - Workforce skill\n");
       printf(" SEXP - Service experience\n");
       printf(" UMTG - Use of modern technologies\n");
       printf(" SCED - Required supply or service schedule\n");
       printf(" PMEX - Process experience\n");
       printf(" PDTH - Process documentation thoroughness\n");
       printf(" RISK - Risk to be eliminated by rules and regulations or process\n");
       printf(" RVOL - Requirement volatility\n");
       printf("Input the cell values carefully ...");getche();
       printf("\n");
       n=15;
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("Cell [%d, %d] :",row+1,col+1);
			//scanf("%f",&fmcdm[row][col]);
			fmcdm[row][col]=(random(8)*1.0)+1.0;
		}
       }
       // display the input matrix data
       clrscr();
       printf("Input matrix ...");
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f ",fmcdm[row][col]);
		}
		delay(100);
		printf("\n");
       }
       printf("---------------------------");
       printf("\n");
       printf("Normalizing the input matrix ... ...");
       printf("\n");
       // normalization of input matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			maxval=max(fmcdm[row][col],fmcdm[col][row]);
			normalized[row][col]=fmcdm[row][col]/maxval;
		}
       }
       // display normalized matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f  ",normalized[row][col]);
		}
		printf("\n");
		delay(100);
       }
       printf("Press any key to continue ...");
       getche();
       printf("\n");
       // computing minimum of each row
       for(row=0;row<=(n-1);row++)
       {
		tmin=1000.0;
		for(col=0;col<=(n-1);col++)
		{
			if(normalized[row][col]<tmin){tmin=normalized[row][col];}
		}
		fprimex[row]=tmin;
       }
       // displaying fprimex row matrix
       printf("Weihgts : ");
       for(row=0;row<=(n-1);row++)
       {
		printf("%4.3f ",fprimex[row]);
       }
       printf("\n");
       printf("Press any key to continue ...");
       getche();
       // computing optimized value
       opt_val=0.0;
       for(row=0;row<=(n-1);row++)
       {
		if (fprimex[row]>opt_val){opt_val=fprimex[row];}
       }
       printf("\n");
       printf("Result (Max-Min) = %4.3f",opt_val);
       printf("\n");
       // computing average of weights
       sum=0.0;
       for(row=0;row<=(n-1);row++)
       {
	       sum=sum+fprimex[row];
       }
       avg=sum/n;
       printf("Average of weights: %3.2f",avg);
       printf("\n");
       printf("Press any key to continue ...");
       getche();
       // Risk Mitigation Begins
       for(row=0;row<n;row++)
       {
		if(fprimex[row]>0.1)
		{
			for(col=0;col<n;col++)
			{
				if((normalized[row][col]>0.5)&&(row!=col))
				{

					if((row==0)&&(col==1))
					{
						printf("\n");
						printf("RELY-DURN: Reliability with limited duration of supply or service");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==2))
					{
						printf("\n");
						printf("RELY-CPLX: Reliability with complex job or product type");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==3))
					{
						printf("\n");
						printf("RELY-CPIS: Reliability upon complementary infrastructure is required");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==4))
					{
						printf("\n");
						printf("RELY-CADP: Reliability for customer skill and adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==5))
					{
						printf("\n");
						printf("RELY-SCAP: Reliable capability of supplier or service provider is essential");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==6))
					{
						printf("\n");
						printf("RELY-WSZE: Reliable optimum size of workforce of supplier or service provider is highly required");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==7))
					{
						printf("\n");
						printf("RELY-WSKL: Reliable workforce skill is mandatory for supplier or service provider");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==8))
					{
						printf("\n");
						printf("RELY-SEXP: Reliable experience in relevant field is suggested for bidder");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==9))
					{
						printf("\n");
						printf("RELY-UMTG: Reliable usage of modern technologies by the supplier or service provider");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==10))
					{
						printf("\n");
						printf("RELY-SCED: Reliability to supply or service providing within tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==11))
					{
						printf("\n");
						printf("RELY-PMEX: Reliable experience for customer for similar supply or service process");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==12))
					{
						printf("\n");
						printf("RELY-PDTH: Reliable process documents with thoroughness is required");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==13))
					{
						printf("\n");
						printf("RELY-RISK: Reliability for risk assumptions by assessors");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==0)&&(col==14))
					{
						printf("\n");
						printf("RELY-RVOL: Reliability to non volatility of requirements");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==0))
					{
						printf("\n");
						printf("DURN-RELY: Optimized duration of procured product or service should be reliably calculated");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==2))
					{
						printf("\n");
						printf("DURN-CPLX: Optimized duration determination for particular level of job complexity");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==3))
					{
						printf("\n");
						printf("DURN-CPIS: Optimized duration determination for complementary infrastructure development");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==4))
					{
						printf("\n");
						printf("DURN-CADP: Optimized duration determination for development of customer skills and adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==5))
					{
						printf("\n");
						printf("DURN-SCAP: Optimized duration determination as per supplier's or provider's capability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==6))
					{
						printf("\n");
						printf("DURN-WSZE: Optimized date line determination to do the job with supplier's or provider’s workforce size");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==7))
					{
						printf("\n");
						printf("DURN-WSKL: Optimized date line determination to do the job with supplier's or provider’s workforce skills");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==8))
					{
						printf("\n");
						printf("DURN-SEXP: Optimized date line determination to do the job with supplier's or provider’s relevant experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==9))
					{
						printf("\n");
						printf("DURN-UMTG: Optimized date line determination to do the job with supplier's or provider’s usage of modern technologies");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==10))
					{
						printf("\n");
						printf("DURN-SCED: Optimized duration determination to do the job within tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==11))
					{
						printf("\n");
						printf("DURN-PMEX: Optimized date line determination to do the job with existing process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==12))
					{
						printf("\n");
						printf("DURN-PDTH: Optimized duration determination to do the job as per the thoroughness of documentations");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==13))
					{
						printf("\n");
						printf("DURN-RISK: Optimized duration determination to do the job avoiding maximum risk");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==1)&&(col==14))
					{
						printf("\n");
						printf("DURN-RVOL: Maximum duration determination to do the job with provision of requirement volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==0))
					{
						printf("\n");
						printf("CPLX-RELY: Optimization of product or job complexity to maximize reliability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==1))
					{
						printf("\n");
						printf("CPLX-DURN: Optimization of product or job complexity to supply, install or service providing within limited duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==3))
					{
						printf("\n");
						printf("CPLX-CPIS: Optimization of product or job complexity to minimize the requirement of complementary product infrastructure");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==4))
					{
						printf("\n");
						printf("CPLX-CADP: Optimization of product or job complexity to minimize customer's skills and adaptability requirements");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==5))
					{
						printf("\n");
						printf("CPLX-SCAP: Optimization of product or job complexity to minimize bidder's skills and capability requirements");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==6))
					{
						printf("\n");
						printf("CPLX-WSZE: Optimization of product or job complexity for best fit of bidder's work force size");							printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==7))
					{
						printf("\n");
						printf("CPLX-WSKL: Optimization of product or job complexity for best fit of bidder's work force skill");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==8))
					{
						printf("\n");
						printf("CPLX-SEXP: Optimization of product or job complexity for best fit of bidder's relevant service experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==9))
					{
						printf("\n");
						printf("CPLX-UMTG: Optimization of product or job complexity for best fit of bidder's usage of modern technologies");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==10))
					{
						printf("\n");
						printf("CPLX-SCED: Optimization of product or job complexity for delivering product or service within tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==11))
					{
						printf("\n");
						printf("CPLX-PMEX: Optimization of product or job complexity for best fit of process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==12))
					{
						printf("\n");
						printf("CPLX-PDTH: Optimization of product or job complexity for best fit of available process documents thoroughness");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==13))
					{
						printf("\n");
						printf("CPLX-RISK: Optimization of product or job complexity to avoid all potential risks");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==2)&&(col==14))
					{
						printf("\n");
						printf("CPLX-RVOL: Optimize product or job complexity to minimize requirements volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==0))
					{
						printf("\n");
						printf("CPIS-RELY: Complementary Product or service Infrastructure is required to be reliable upon situation demands");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==1))
					{
						printf("\n");
						printf("CPIS-DURN: Complementary product or service infrastructure is required to be installed within limited duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==2))
					{
						printf("\n");
						printf("CPIS-CPLX: Complementary product or service infrastructure is required be minimized complexity");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==4))
					{
						printf("\n");
						printf("CPIS-CADP: Complementary product or service infrastructure needed is required to be adapted by customers");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==5))
					{
						printf("\n");
						printf("CPIS-SCAP: Complementary product or service infrastructure is required to be suited to supplier or service provider’s capability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==6))
					{
						printf("\n");
						printf("CPIS-WSZE: Complementary product or service infrastructure is required to be suited for supplier and customer's workforce size");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==7))
					{
						printf("\n");
						printf("CPIS-WSKL: Complementary product or service infrastructure is required to best suited for supplier and customer's workforce skill");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==8))
					{
						printf("\n");
						printf("CPIS-SEXP: Complementary product or service infrastructure is required to be suited for bidder's experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==9))
					{
						printf("\n");
						printf("CPIS-UMTG: Complementary product or service infrastructure is required to be suited to supplier or service provider's and customer's usage to modern technologies");
						printf("[1].Resolved [2].Skipped :");							getche();
					}
					if((row==3)&&(col==10))
					{
						printf("\n");
						printf("CPIS-SCED: Complementary product or service infrastructure is required to be suited for proper supply, installation or service within tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==11))
					{
						printf("\n");
						printf("CPIS-PMEX: Complementary product or service infrastructure is required to suitable for bidder's and customer’s relevant process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==12))
					{
						printf("\n");
						printf("CPIS-PDTH: Complementary product or service infrastructure is required to be matched with process documentation thoroughness");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==13))
					{
						printf("\n");
						printf("CPIS-RISK: Complementary product or service infrastructure is required to be risk less");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==3)&&(col==14))
					{
						printf("\n");
						printf("CPIS-RVOL: Complementary product or service infrastructure is required to be sufficient to adjust the requirement volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==0))
					{
						printf("\n");
						printf("CADP-RELY: Customer's adaptability is required to be reliably favorable for new procurement project items and implementation");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==1))
					{
						printf("\n");
						printf("CADP-DURN: Customer's adaptability to accept and increase skills and technical knowhow within limited duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==2))
					{
						printf("\n");
						printf("CADP-CPLX: Customer's adaptability is required to accept any level of complexity of product or services");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==3))
					{
						printf("\n");
						printf("CADP-CPIS: Customer's adaptability is required to accept complementary product or infrastructure if needed");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==5))
					{
						printf("\n");
						printf("CADP-SCAP: Customer's adaptability is required to be adjusted with supplier’s capability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==6))
					{
						printf("\n");
						printf("CADP-WSZE: Customer is required to be adaptive to work with supplier or service provider with any workforce size");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==7))
					{
						printf("\n");
						printf("CADP-WSKL: Customer is required to be adaptive to work with supplier or service provider of different level of workforce skill");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==8))
					{
						printf("\n");
						printf("CADP-SEXP: Customer is required to be adaptive to various different level of experienced supplier or service provider");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==9))
					{
						printf("\n");
						printf("CADP-UMTG: Customer is required to be adaptive to using modern technologies");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==10))
					{
						printf("\n");
						printf("CADP-SCED: Customer is required to be adaptive to work within tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==11))
					{
						printf("\n");
						printf("CADP-PMEX: Customer is required to be adaptive to procurement process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==12))
					{
						printf("\n");
						printf("CADP-PDTH: Customer is required to be adaptive to various level of thoroughness to process documentations");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==13))
					{
						printf("\n");
						printf("CADP-RISK: Customer is required to be adaptive to possible risk situations");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==4)&&(col==14))
					{
						printf("\n");
						printf("CADP-RVOL: Customer is required to be adaptive for risk volatility found");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==0))
					{
						printf("\n");
						printf("SCAP-RELY: Supplier or service provider's capability should be reliable for doing the job");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==1))
					{
						printf("\n");
						printf("SCAP-DURN: Supplier or service provider is required to be capable to do the job within limited duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==2))
					{
						printf("\n");
						printf("SCAP-CPLX: Supplier or service provider is required to be capable to do jobs with any level of complexity");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==3))
					{
						printf("\n");
						printf("SCAP-CPIS: Supplier or service provider is required to be capable with any complementary product or service structure available or installed or sanctioned");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==4))
					{
						printf("\n");
						printf("SCAP-CADP: Supplier or service provider is required to be capable to work with customer of any level of adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==6))
					{
						printf("\n");
						printf("SCAP-WSZE: Supplier or service provider is required to be capable to work with customer of any size of workforce");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==7))
					{
						printf("\n");
						printf("SCAP-WSKL: Supplier or service provider is required to be capable to work with customer of any level of workforce skills");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==8))
					{
						printf("\n");
						printf("SCAP-SEXP: Supplier or service provider is required to be capable to achieve different level of relevant service experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==9))
					{
						printf("\n");
						printf("SCAP-UMTG: Supplier or service provider is required to be capable to cope with the usage of modern technologies");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==10))
					{
						printf("\n");
						printf("SCAP-SCED: Supplier or service provider is required to be capable to work within tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==11))
					{
						printf("\n");
						printf("SCAP-PMEX: Supplier or service provider is required to be capable to cope with required process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==12))
					{
						printf("\n");
						printf("SCAP-PDTH: Supplier or service provider is required to be capable to work with any level of thoroughness of product documentations");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==13))
					{
						printf("\n");
						printf("SCAP-RISK: Supplier or service provider is required to be capable to work with high risk potentialities");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==5)&&(col==14))
					{
						printf("\n");
						printf("SCAP-RVOL: Supplier or service provider is required to be capable to cope with requirements volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==0))
					{
						printf("\n");
						printf("WSZE-RELY: Optimized workforce size of supplier or service provider is required to be reliable to achieve successful completion of job ordered");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==1))
					{
						printf("\n");
						printf("WSZE-DURN: Optimized workforce size of supplier or service provider is required to finish any assignments within limited duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==2))
					{
						printf("\n");
						printf("WSZE-CPLX: Optimized workforce size of supplier or service provider is required to do jobs given in any complexity level");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==3))
					{
						printf("\n");
						printf("WSZE-CPIS: Optimized workforce size of supplier or service provider is required to cope with the complementary infrastructure available");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==4))
					{
						printf("\n");
						printf("WSZE-CADP: Optimized workforce size of supplier or service provider is required to adjust with customer’s adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==5))
					{
						printf("\n");
						printf("WSZE-SCAP: Optimized workforce size of supplier or service provider is required to be maximized capability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==7))
					{
						printf("\n");
						printf("WSZE-WSKL: Optimized workforce size of supplier or service provider is required to be of maximum required skills");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==8))
					{
						printf("\n");
						printf("WSZE-SEXP: Optimized workforce size of supplier or service provider is required to have sufficient relevant service experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==9))
					{
						printf("\n");
						printf("WSZE-UMTG: Optimized workforce size of supplier or service provider is required to have using modern technologies");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==10))
					{
						printf("\n");
						printf("WSZE-SCED: Optimized workforce size of supplier or service provider is required to finish any given job within tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==11))
					{
						printf("\n");
						printf("WSZE-PMEX: Optimized workforce size of supplier or service provider is required to have adequate relevant process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==12))
					{
						printf("\n");
						printf("WSZE-PDTH: Optimized workforce size of supplier or service provider is required to work with available thoroughness of process documentations");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==13))
					{
						printf("\n");
						printf("WSZE-RISK: Optimized workforce size of supplier or service provider is required to work with maximum risk potentialities");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==6)&&(col==14))
					{
						printf("\n");
						printf("WSZE-RVOL: Optimized workforce size of supplier or service provider is required to be fit for requirement volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==0))
					{
						printf("\n");
						printf("WSKL-RELY: Workforce skills of supplier or service provider is required to be reliable for successful implementation of ordered job");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==1))
					{
						printf("\n");
						printf("WSKL-DURN: Workforce skills of supplier or service provider is required to be sufficient for successful completion of order job within limited duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==2))
					{
						printf("\n");
						printf("WSKL-CPLX: Workforce skills of supplier or service provider is required to be sufficient for facing the complexity of the ordered job or product");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==3))
					{
						printf("\n");
						printf("WSKL-CPIS: Workforce skills of supplier or service provider is required to be sufficient for available complementary infrastructure");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==4))
					{
						printf("\n");
						printf("WSKL-CADP: Workforce skills of supplier or service provider is required to be suitable for matching with customer’s adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==5))
					{
						printf("\n");
						printf("WSKL-SCAP: Workforce skills of supplier or service provider is required to have proper capability to fit in the required job");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==6))
					{
						printf("\n");
						printf("WSKL-WSZE: Workforce skills of supplier or service provider is required to be optimized with workforce size");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==8))
					{
						printf("\n");
						printf("WSKL-SEXP: Workforce skills of supplier or service provider is required to consist of significant relevant service experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==9))
					{
						printf("\n");
						printf("WSKL-UMTG: Workforce skill of supplier or service provider is required to consist of modern technology usage");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==10))
					{
						printf("\n");
						printf("WSKL-SCED: Workforce skill of supplier or service provider is required to be suitable to cope with tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==11))
					{
						printf("\n");
						printf("WSKL-PMEX: Workforce skill of supplier or service provider is required to consist for relevant process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==12))
					{
						printf("\n");
						printf("WSKL-PDTH: Workforce skill of supplier or service provider is required to cope with available thoroughness of process documentation");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==13))
					{
						printf("\n");
						printf("WSKL-RISK: Workforce skill of supplier or service provider is required to be sufficient for managing risk potentialities");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==7)&&(col==14))
					{
						printf("\n");
						printf("WSKL-RVOL: Workforce skill of supplier or service provider is required to be fit for requirement volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==0))
					{
						printf("\n");
						printf("SEXP-RELY: Relevant service experience of bidder should have sufficient reliability for doing bidding job");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==1))
					{
						printf("\n");
						printf("SEXP-DURN: Relevant service experience of bidder should show the jobs done within limited duration successfully");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==2))
					{
						printf("\n");
						printf("SEXP-CPLX: Relevant service experience of bidder should show the successful works with various level of complexity");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==3))
					{
						printf("\n");
						printf("SEXP-CPIS: Relevant service experience of bidder should show the successful work with complementary product or service infrastructure");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==4))
					{
						printf("\n");
						printf("SEXP-CADP: Relevant service experience of bidder should show the fitness to work with various level of customer’s adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==5))
					{
						printf("\n");
						printf("SEXP-SCAP: Relevant service experience of bidder should show the fitness of relevant service capability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==6))
					{
						printf("\n");
						printf("SEXP-WSZE: Relevant service experience of bidder should show the fitness to work with different workforce size");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==7))
					{
						printf("\n");
						printf("SEXP-WSKL: Relevant service experience of bidder should show the successful achievement of adequate workforce skills");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==9))
					{
						printf("\n");
						printf("SEXP-UMTG: Relevant service experience of bidder should show the history of modern technology usage");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==10))
					{
						printf("\n");
						printf("SEXP-SCED: Relevant service experience of bidder should show the history of successful completion of assignments within tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==11))
					{
						printf("\n");
						printf("SEXP-PMEX: Relevant service experience of bidder should show significant process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==12))
					{
						printf("\n");
						printf("SEXP-PDTH: Relevant service experience of bidder should show the history to cope with available thoroughness of process documentations");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==13))
					{
						printf("\n");
						printf("SEXP-RISK: Relevant service experience of bidder should show the history of successful cope with risk potentialities");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==8)&&(col==14))
					{
						printf("\n");
						printf("SEXP-RVOL: Relevant service experience of bidder should show the history of adjustment with requirement volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==0))
					{
						printf("\n");
						printf("UMTG-RELY: Bidder's usage of modern technology is required to have significant reliability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==1))
					{
						printf("\n");
						printf("UMTG-DURN: Bidder's usage of modern technology is required to have success to finish job within limited duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==2))
					{
						printf("\n");
						printf("UMTG-CPLX: Bidder's usage of modern technology is required to be fit for any level of job or product complexity");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==3))
					{
						printf("\n");
						printf("UMTG-CPIS: Bidder's usage of modern technology is required to show coping up any complementary product or service infrastructure available");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==4))
					{
						printf("\n");
						printf("UMTG-CADP: Bidder's usage of modern technology is required to adjust with customer’s adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==5))
					{
						printf("\n");
						printf("UMTG-SCAP: Bidder's usage of modern technology is required to show uplift their capability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==6))
					{
						printf("\n");
						printf("UMTG-WSZE: Bidder's usage of modern technology is required to optimize workforce size");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==7))
					{
						printf("\n");
						printf("UMTG-WSKL: Bidder's usage of modern technology is required to show significant workforce skills");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==8))
					{
						printf("\n");
						printf("UMTG-SEXP: Bidder's usage of modern technology is required to show significant service experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==10))
					{
						printf("\n");
						printf("UMTG-SCED: Bidder's usage of modern technology is required to show history of successful job completion within tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==11))
					{
						printf("\n");
						printf("UMTG-PMEX: Bidder's usage of modern technology is required to be related with relevant process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==12))
					{
						printf("\n");
						printf("UMTG-PDTH: Bidder's usage of modern technology is required to be overcoming the barriers of available thoroughness of process documentations");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==13))
					{
						printf("\n");
						printf("UMTG-RISK: Bidder's usage of modern technology is required to be minimizing risk potentialities");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==9)&&(col==14))
					{
						printf("\n");
						printf("UMTG-RVOL: Bidder's usage of modern technology is required to be cope able with any kind of requirement volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==0))
					{
						printf("\n");
						printf("SCED-RELY: Procurement schedule to be fixed for required reliability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==1))
					{
						printf("\n");
						printf("SCED-DURN: Procurement schedule to be fixed for suitable duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==2))
					{
						printf("\n");
						printf("SCED-CPLX: Procurement schedule to be fixed as per the complexity of job, product or service");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==3))
					{
						printf("\n");
						printf("SCED-CPIS: Procurement schedule to be fixed as per complementary infrastructure available");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==4))
					{
						printf("\n");
						printf("SCED-CADP: Procurement schedule to be fixed as per customers adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==5))
					{
						printf("\n");
						printf("SCED-SCAP: Procurement schedule to be fixed as per bidder's capability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==6))
					{
						printf("\n");
						printf("SCED-WSZE: Procurement schedule to be fixed as per bidder's workforce size");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==7))
					{
						printf("\n");
						printf("SCED-WSKL: Procurement schedule to be fixed as per bidder's workforce skill");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==8))
					{
						printf("\n");
						printf("SCED-SEXP: Procurement schedule to be fixed as per bidder's relevant service experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==9))
					{
						printf("\n");
						printf("SCED-UMTG: Procurement schedule to be fixed as per bidder's usage of modern technologies");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==11))
					{
						printf("\n");
						printf("SCED-PMEX: Procurement schedule to be fixed as per bidder's relevant process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==12))
					{
						printf("\n");
						printf("SCED-PDTH: Procurement schedule to be fixed as per available thoroughness of documentations");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==13))
					{
						printf("\n");
						printf("SCED-RISK: Procurement schedule to be fixed as per risk factors or potentialities");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==10)&&(col==14))
					{
						printf("\n");
						printf("SCED-RVOL: Procurement schedule to be fixed as per chances of requirement volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==0))
					{
						printf("\n");
						printf("PMEX-RELY: Bidder's process experience should be significantly reliable");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==1))
					{
						printf("\n");
						printf("PMEX-DURN: Bidder's process experience should be sufficient to ensure assignment finish within limited duration");
						printf("[1].Resolved [2].Skipped :");							getche();
					}
					if((row==11)&&(col==2))
					{
						printf("\n");
						printf("PMEX-CPLX: Bidder's process experience should be sufficient to ensure assignment with any level of complexity to be done");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==3))
					{
						printf("\n");
						printf("PMEX-CPIS: Bidder's process experience should be sufficient to ensure assignment to be done with available complementary infrastructure");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==4))
					{
						printf("\n");
						printf("PMEX-CADP: Bidder's process experience should be shown fit to work with customer’s adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==5))
					{
						printf("\n");
						printf("PMEX-SCAP: Bidder's process experience should be shown to have significant capability to do the assignment");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==6))
					{
						printf("\n");
						printf("PMEX-WSZE: Bidder's process experience should be shown optimized for available workforce size");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==7))
					{
						printf("\n");
						printf("PMEX-WSKL: Bidder's process experience should be shown sufficient for available workforce skill");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==8))
					{
						printf("\n");
						printf("PMEX-SEXP: Bidder's process experience should significantly comes from service experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==9))
					{
						printf("\n");
						printf("PMEX-UMTG: Bidder's process experience should hold sufficient usage of modern technologies");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==10))
					{
						printf("\n");
						printf("PMEX-SCED: Bidder's process experience should hold the success of assignment with tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==12))
					{
						printf("\n");
						printf("PMEX-PDTH: Bidder's process experience should consist of working record with limited thoroughness of documentations");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==13))
					{
						printf("\n");
						printf("PMEX-RISK: Bidder's process experience should consists of success record coping up different type of risk potentialities");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==11)&&(col==14))
					{
						printf("\n");
						printf("PMEX-RVOL: Bidder's process experience should consist of significant record to work with requirement volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==0))
					{
						printf("\n");
						printf("PDTH-RELY: Process documentation thoroughness is required to be significantly reliable");
						printf("[1].Resolved [2].Skipped :");							getche();
					}
					if((row==12)&&(col==1))
					{
						printf("\n");
						printf("PDTH-DURN: Process documentation thoroughness is to be suitable for proper project implementation within limited duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==2))
					{
						printf("\n");
						printf("PDTH-CPLX: Process documentation thoroughness is to be optimized to product or service complexity");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==3))
					{
						printf("\n");
						printf("PDTH-CPIS: Process documentation thoroughness is to be suited for complementary infrastructure");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==4))
					{
						printf("\n");
						printf("PDTH-CADP: Process documentation thoroughness is to be suitable for customer's adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==5))
					{
						printf("\n");
						printf("PDTH-SCAP: Process documentation thoroughness is to be suitable for bidder's capability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==6))
					{
						printf("\n");
						printf("PDTH-WSZE: Process documentation thoroughness is to be convenient for bidder's workforce size");
						printf("[1].Resolved [2].Skipped :");							getche();
					}
					if((row==12)&&(col==7))
					{
						printf("\n");
						printf("PDTH-WSKL: Process documentation thoroughness is to be suited for bidder's workforce skill");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==8))
					{
						printf("\n");
						printf("PDTH-SEXP: Process documentation thoroughness is to be sufficient to understand by bidder from relevant service experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==9))
					{
						printf("\n");
						printf("PDTH-UMTG: Process documentation thoroughness is to be convenient for modern technology usage");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==10))
					{
						printf("\n");
						printf("PDTH-SCED: Process documentation thoroughness is to be convenient for assignment with tight schedule");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==11))
					{
						printf("\n");
						printf("PDTH-PMEX: Process documentation thoroughness is to be suited for bidder's relevant process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==12)&&(col==13))
					{
						printf("\n");
						printf("PDTH-RISK: Process documentation thoroughness is to cover the risk potentialities");
						printf("[1].Resolved [2].Skipped :");							getche();
					}
					if((row==12)&&(col==14))
					{
						printf("\n");
						printf("PDTH-RVOL: Process documentation thoroughness is to be suited for requirement volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==0))
					{
						printf("\n");
						printf("RISK-RELY: Risk potentialities is to be optimized with reliable supporting activities");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==1))
					{
						printf("\n");
						printf("RISK-DURN: Risk potentialities is to be optimized with assignment duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==2))
					{
						printf("\n");
						printf("RISK-CPLX: Risk potentialities is to be optimized for assignment complexity");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==3))
					{
						printf("\n");
						printf("RISK-CPIS: Risk potentialities is to be optimized for available complementary infrastructure");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==4))
					{
						printf("\n");
						printf("RISK-CADP: Risk potentialities is to be optimized with customer's adaptability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==5))
					{
						printf("\n");
						printf("RISK-SCAP: Risk potentialities is to be optimized with bidder's capability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==6))
					{
						printf("\n");
						printf("RISK-WSZE: Risk potentialities is to be optimized for bidder's available workforce size");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==7))
					{
						printf("\n");
						printf("RISK-WSKL: Risk potentialities is to be optimized for bidder's available workforce skill");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==8))
					{
						printf("\n");
						printf("RISK-SEXP: Risk potentialities is to be optimized for bidder's relevant service experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==9))
					{
						printf("\n");
						printf("RISK-UMTG: Risk potentialities is to be optimized for modern technology usage");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==10))
					{
						printf("\n");
						printf("RISK-SCED: Risk potentialities is to be optimized for tight assignment schedule");
						printf("[1].Resolved [2].Skipped :");							getche();
					}
					if((row==13)&&(col==11))
					{
						printf("\n");
						printf("RISK-PMEX: Risk potentialities is to be optimized for relevant process experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==12))
					{
						printf("\n");
						printf("RISK-PDTH: Risk potentialities is to be optimized with process documentation thoroughness");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==13)&&(col==14))
					{
						printf("\n");
						printf("RISK-RVOL: Risk potentialities is to be optimized for requirement volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==0))
					{
						printf("\n");
						printf("RVOL-RELY: Requirement volatility to be assessed for expected reliability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==1))
					{
						printf("\n");
						printf("RVOL-DURN: Requirement volatility to be assessed for fixed assignment duration");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==2))
					{
						printf("\n");
						printf("RVOL-CPLX: Requirement volatility to be assessed for assignment complexity");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==3))
					{
						printf("\n");
						printf("RVOL-CPIS: Requirement volatility to be assessed for available complementary infrastructure");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==4))
					{
						printf("\n");
						printf("RVOL-CADP: Requirement volatility to be assessed as per customer's volatility");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==5))
					{
						printf("\n");
						printf("RVOL-SCAP: Requirement volatility to be assessed as per bidder's capability");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==6))
					{
						printf("\n");
						printf("RVOL-WSZE: Requirement volatility to be assessed to cope with bidder's workforce size");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==7))
					{
						printf("\n");
						printf("RVOL-WSKL: Requirement volatility to be assessed to cope with bidder's workforce skill");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==8))
					{
						printf("\n");
						printf("RVOL-SEXP: Requirement volatility to be assessed to cope with bidder's service experience");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==9))
					{
						printf("\n");
						printf("RVOL-UMTG: Requirement volatility to be assessed to adjust with the usage of available modern technologies");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==10))
					{
						printf("\n");
						printf("RVOL-SCED: Requirement volatility to be assessed to adjust with scheduling");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
					if((row==14)&&(col==11))
					{
						printf("\n");
						printf("RVOL-PMEX: Requirement volatility is to assessed for the adjustment with process experience available");
						printf("[1].Resolved [2].Skipped :Requirement volatility to be assessed to adjust with the usage of available modern technologies");
						getche();
					}
					if((row==14)&&(col==12))
					{
						printf("\n");
						printf("RVOL-PDTH: Requirement volatility is to be assessed for the adjustment with available process documents thoroughness");
						printf("[1].Resolved [2].Skipped :Requirement volatility to be assessed to adjust with the usage of available modern technologies");
						getche();
					}
					if((row==14)&&(col==13))
					{
						printf("\n");
						printf("\nRVOL-RISK: Requirement volatility is to be assessed for optimizing risk potentialities");
						printf("[1].Resolved [2].Skipped :");
						getche();
					}
				}
			}
		}
       }
       printf("\n");
       printf("Press any key to return to Main Menu ... ...");
       getche();
	display_menu();
}

int max(int x, int y)
{
	if (x>y) return x;
	else return y;
}

void bidder_selector()
{
	clrscr();
	int ch;
	gotoxy(10,5);printf("[1]. Bidders_Entry");
	gotoxy(10,6);printf("[2]. Decision");
	gotoxy(10,7);printf("--------------");
	gotoxy(10,8);printf("[3]. Back");
	gotoxy(10,10);printf("Enter Choice [1~3]: ");
	scanf("%d",&ch);
	if(ch==3){main();}
	if(ch==1){bidders_entry();}
	if(ch==2){decision();}

}
void bidders_entry()
{
	int n,i,s;
	offers bidders_offer[10];

	offers readoffers(int i); // function prototype
	int compute_feasibility(offers bidders_offer);// function prototype

	// ---- Inventory specifications and Order Qty computation --- //
	clrscr();
	printf("Inventory Specifications: ");
	printf("\nAnnual Demand in Quantity: ");
	//scanf("%f",&annual_demand);
	annual_demand=(random(1600)*1.0)+1.0;
	printf("%5.2f\n",annual_demand);
	printf("Enter Order Cost: ");
	//scanf("%f",&order_cost);
	order_cost=(random(500)*1.0)+1.0;
	printf("%5.2f\n",order_cost);
	printf("Enter Holding Cost per unit: ");
	//scanf("%f",&holding_cost);
	holding_cost=(random(10)*1.0)+1.0;
	printf("%5.2f\n",holding_cost);
	ooq=(2*annual_demand*order_cost);
	ooq=(ooq/holding_cost);
	ooq=sqrt(ooq);
	printf("\n");
	printf("Optimum Order Quantity: %5.2f",ooq);
	printf("\n");
	printf("Press ENTER ...");
	getche();
	// ---- Bidders offer with quantity discount ----- //

	clrscr();
	printf("Enter the number of bidders [2~10]:");
	//scanf("%d",&n);
	n=10;
	if((n<=1)||(n>10))
	{
		printf("Number of bidders out of range...");
		getche();
		main();
	}

	for(i=0;i<n;i++)
	{
		bidders_offer[i]=readoffers(i);
		delay(500);
	}
	printf("\n---------------------------");

	clrscr();
	printf("\n");
	for(i=0;i<n;i++)
	{
		feasible_offers[i]=compute_feasibility(bidders_offer[i]);
		if(feasible_offers[i]==0)
		{
			printf("  Infeasible Offer");
		}
		else
		{
			printf("  Feasible Offer");
		}
		//getche();
		delay(1000);
	}
	clrscr();
	printf("Primarily selected bidders :\n");
	s=0;
	for(i=0;i<n;i++)
	{
		if(feasible_offers[i]==1)
		{
			printf("Bidder - %d Offer: 1st Price %5.2f for Qty %5.2f 2nd Price %5.2f for more qty",s+1,bidders_offer[i].price_rate,bidders_offer[i].qty,bidders_offer[i].price_break);
			s=s+1;
		}
		printf("\n");
	}
	numberofselectedbidders=s;
	printf("Number of primarily selected bidders: %d",s);
	printf("\nPress any key to continue ...");
	getche();
	bidder_selector();
}
offers readoffers(int i)
{
	offers biddersoffer;
	printf("\n");
	printf("Bidder [%d]:",i+1);
	printf("\nQuation: ");
	//scanf("%f",&biddersoffer.price_rate);
	biddersoffer.price_rate=(random(100)*1.0)+1.0;
	printf("%5.2f",biddersoffer.price_rate);
	printf("\nQuantity: ");
	//scanf("%f",&biddersoffer.qty);
	biddersoffer.qty=(random(1500)*1.0)+1.0;
	printf("%5.2f",biddersoffer.qty);
	printf("\nQuantity Discount Quotation: ");
	//scanf("%f",&biddersoffer.price_break);
	biddersoffer.price_break=(random(90)*1.0)+1.0;
	printf("%5.2f",biddersoffer.price_break);

	return(biddersoffer);

}
int compute_feasibility(offers bidders_offer)
{
	float a;
	float b;
	float c;
	float eoq;
	float ym;

	printf("\nQuation: %5.2f",bidders_offer.price_rate);
	printf("\nQuantity: %5.2f",bidders_offer.qty);
	printf("\nQuantity Discount Quotation: %5.2f",bidders_offer.price_break);

	// computing economic order quantity and checking feaibility using price break
	ym=bidders_offer.price_rate*annual_demand;
	ym=ym+(order_cost*annual_demand)/ooq;
	ym=ym+((holding_cost*ooq)/2);

	a=1.0;

	b=(2*((bidders_offer.price_break*annual_demand)-ym));
	b=b/holding_cost;

	c=(2*order_cost*annual_demand)/holding_cost;

	// calculation of r1=((-b)+sqrt((b*b)-(4*a*c)))/(2*a);
	r1=((b*b)-(4*a*c));
	r1=sqrt(r1);
	r1=(r1-b)/(2*a);

	// calculation of r2=((-b)-sqrt((b*b)-(4*a*c)))/(2*a);
	r2=((b*b)-(4*a*c));
	r2=sqrt(r2);
	r2=(r2+b)*1.0;
	r2=r2/(2*a);

	printf("\n");
	printf("r1  r2 = %5.2f  %5.2f",r1,r2);
	if(r1>0){eoq=r1;}
	else {eoq=r2;}
	printf("  EOQ :%5.2f",eoq);

	if((bidders_offer.qty>=ooq)&&(bidders_offer.qty<=eoq))
	{
		return(1);//feasible offer
	}
	else
	{
		return(0);//infeasible offer
	}
}

void decision()
{
	float assessor1_rating_a[5][5];
	float assessor1_rating_b[5][5];
	float assessor1_rating_c[5][5];

	float assessor2_rating_a[5][5];
	float assessor2_rating_b[5][5];
	float assessor2_rating_c[5][5];

	float assessor3_rating_a[5][5];
	float assessor3_rating_b[5][5];
	float assessor3_rating_c[5][5];

	float assessork_rating_a[5][5];
	float assessork_rating_b[5][5];
	float assessork_rating_c[5][5];

	float bidders_rating_c1_a[10][3];
	float bidders_rating_c1_b[10][3];
	float bidders_rating_c1_c[10][3];

	float bidders_rating_c2_a[10][3];
	float bidders_rating_c2_b[10][3];
	float bidders_rating_c2_c[10][3];

	float bidders_rating_c3_a[10][3];
	float bidders_rating_c3_b[10][3];
	float bidders_rating_c3_c[10][3];

	float bidders_rating_c4_a[10][3];
	float bidders_rating_c4_b[10][3];
	float bidders_rating_c4_c[10][3];

	float bidders_rating_c5_a[10][3];
	float bidders_rating_c5_b[10][3];
	float bidders_rating_c5_c[10][3];

	float bidders_rating_aggregated_a[10][5];
	float bidders_rating_aggregated_b[10][5];
	float bidders_rating_aggregated_c[10][5];

	float ej_a[5];
	float ej_b[5];
	float ej_c[5];

	float wj_a[5];
	float wj_b[5];
	float wj_c[5];

	float r_matrix_a[10][5];
	float r_matrix_b[10][5];
	float r_matrix_c[10][5];

	float t;
	float sum;
	float avg;
	int i,j,n,s;
	int k;
	int c1c2;
	int c1c3;
	int c1c4;
	int c1c5;
	int c2c3;
	int c2c4;
	int c2c5;
	int c3c4;
	int c3c5;
	int c4c5;
	int t_c1,t_c2,t_c3,t_c4,t_c5;
	float ta;
	float tb;
	float tc;

	float r_max_a;
	float r_max_b;
	float r_max_c;
	float r_min_a;
	float r_min_b;
	float r_min_c;

	float dplus_matrix_a[10][5];
	float dplus_matrix_b[10][5];
	float dplus_matrix_c[10][5];

	float dminus_matrix_a[10][5];
	float dminus_matrix_b[10][5];
	float dminus_matrix_c[10][5];

	float dplus_a[10];
	float dplus_b[10];
	float dplus_c[10];

	float dminus_a[10];
	float dminus_b[10];
	float dminus_c[10];

	float ci_a[10];
	float ci_b[10];
	float ci_c[10];
	float cci[10];
	float ri[10];

	float cci_max;
	float cci_min;

	// --------- Wj computations -------- //
	clrscr();
	printf("--- Decision Criteria Evaluation ---\n");delay(100);
	printf("Decision Criteria :\n");delay(100);
	printf("On-time delivery (C1)\n");delay(100);
	printf("Closeness of relationship with supplier (C2)\n");delay(100);
	printf("Supplier product/service quality (C3)\n");delay(100);
	printf("Supplier operational capability (C4)\n");delay(100);
	printf("Price/Cost (C5)\n");delay(100);
	printf("--- Rating Tools ---\n");delay(100);
	printf("[1]. Equal importance\n");delay(100);
	printf("[2]. Moderately more important\n");delay(100);
	printf("[3]. Strongly more important\n");delay(100);
	printf("[4]. Very strongly important\n");delay(100);
	printf("[5]. Extremely more important\n");delay(100);
	printf("-------------------------------------");delay(100);
	printf("\n");
	printf("Evaluation rating for three assessors is mandatory ...");
	printf("\n");
	printf("\nPress any key to start rating ...");
	getche();
	for(k=0;k<3;k++)
	{
		clrscr();
		printf("Assessor %d Assessment  :\n",k+1);
		printf("--- Rating Tools ---\n");
		printf("[1]. Equal importance\n");
		printf("[2]. Moderately more important\n");
		printf("[3]. Strongly more important\n");
		printf("[4]. Very strongly important\n");
		printf("[5]. Extremely more important\n");
		printf("Enter your evaluation [1-5]: ");
		printf("\n");printf("\n");
		printf("On-time delivery with closeness of relationship with supplier[1~-5]: ");
		//scanf("%d",&c1c2);
		c1c2=(random(5)*1.0)+1.0;
		printf("%d",c1c2);
		delay(200);
		printf("\n");
		printf("Supplier product/service quality with on-time delivery[1~5]: ");
		//scanf("%d",&c1c3);
		c1c3=(random(5)*1.0)+1.0;
		printf("%d",c1c3);
		delay(200);
		printf("\n");
		printf("Supplier operational capability for on-time delivery[1~5]: ");
		//scanf("%d",&c1c4);
		c1c4=(random(5)*1.0)+1.0;
		printf("%d",c1c4);
		delay(200);
		printf("\n");
		printf("Product/Service price/cost for on-time delivery[1~5]: ");
		//scanf("%d",&c1c5);
		c1c5=(random(5)*1.0)+1.0;
		printf("%d",c1c5);
		delay(200);
		printf("\n");
		printf("Closeness of relationship with supplier for product/service quality[1-5]: ");
		//scanf("%d",&c2c3);
		c2c3=(random(5)*1.0)+1.0;
		printf("%d",c2c3);
		delay(200);
		printf("\n");
		printf("Closeness of relationship with supplier over operational capabiligy[1-5]:");
		//scanf("%d",&c2c4);
		c2c4=(random(5)*1.0)+1.0;
		printf("%d",c2c4);
		delay(200);
		printf("\n");
		printf("Closeness of relationship with supplier over price/cost[1~5]:");
		//scanf("%d",&c2c5);
		c2c5=(random(5)*1.0)+1.0;
		printf("%d",c2c5);
		delay(200);
		printf("\n");
		printf("Supplier product/service quality with operational capability[1~5]:");
		//scanf("%d",&c3c4);
		c3c4=(random(5)*1.0)+1.0;
		printf("%d",c3c4);
		delay(200);
		printf("\n");
		printf("Supplier product/service quality with price/cost[1~5]:");
		//scanf("%d",&c3c5);
		c3c5=(random(5)*1.0)+1.0;
		printf("%d",c3c5);
		delay(200);
		printf("\n");
		printf("Price/cost for supplier operational capability[1~5]:");
		//scanf("%d",&c4c5);
		c4c5=(random(5)*1.0)+1.0;
		printf("%d",c4c5);
		delay(200);
		printf("\n");
		if(k==0)
		{
			if(c1c2==1){
				assessor1_rating_a[0][1]=1.0;
				assessor1_rating_b[0][1]=1.0;
				assessor1_rating_c[0][1]=3.0;

				assessor1_rating_a[1][0]=(1.0/3.0);
				assessor1_rating_b[1][0]=1.0;
				assessor1_rating_c[1][0]=1.0;
				}
			if(c1c2==2){
				assessor1_rating_a[0][1]=1.0;
				assessor1_rating_b[0][1]=3.0;
				assessor1_rating_c[0][1]=5.0;

				assessor1_rating_a[1][0]=(1.0/5.0);
				assessor1_rating_b[1][0]=(1.0/3.0);
				assessor1_rating_c[1][0]=1.0;
				}
			if(c1c2==3){
				assessor1_rating_a[0][1]=3.0;
				assessor1_rating_b[0][1]=5.0;
				assessor1_rating_c[0][1]=7.0;

				assessor1_rating_a[1][0]=(1.0/7.0);
				assessor1_rating_b[1][0]=(1.0/5.0);
				assessor1_rating_c[1][0]=(1.0/3.0);
				}
			if(c1c2==4){
				assessor1_rating_a[0][1]=5.0;
				assessor1_rating_b[0][1]=7.0;
				assessor1_rating_c[0][1]=9.0;

				assessor1_rating_a[1][0]=(1.0/9.0);
				assessor1_rating_b[1][0]=(1.0/7.0);
				assessor1_rating_c[1][0]=(1.0/5.0);
				}
			if(c1c2==5){
				assessor1_rating_a[0][1]=7.0;
				assessor1_rating_b[0][1]=9.0;
				assessor1_rating_c[0][1]=9.0;

				assessor1_rating_a[1][0]=(1.0/9.0);
				assessor1_rating_b[1][0]=(1.0/9.0);
				assessor1_rating_c[1][0]=(1.0/7.0);
				}
			if(c1c3==1){
				assessor1_rating_a[0][2]=1.0;
				assessor1_rating_b[0][2]=1.0;
				assessor1_rating_c[0][2]=3.0;

				assessor1_rating_a[2][0]=(1.0/3.0);
				assessor1_rating_b[2][0]=1.0;
				assessor1_rating_c[2][0]=1.0;
				}
			if(c1c3==2){
				assessor1_rating_a[0][2]=1.0;
				assessor1_rating_b[0][2]=3.0;
				assessor1_rating_c[0][2]=5.0;

				assessor1_rating_a[2][0]=(1.0/5.0);
				assessor1_rating_b[2][0]=(1.0/3.0);
				assessor1_rating_c[2][0]=1.0;
				}
			if(c1c3==3){
				assessor1_rating_a[0][2]=3.0;
				assessor1_rating_b[0][2]=5.0;
				assessor1_rating_c[0][2]=7.0;

				assessor1_rating_a[2][0]=(1.0/7.0);
				assessor1_rating_b[2][0]=(1.0/5.0);
				assessor1_rating_c[2][0]=(1.0/3.0);
				}
			if(c1c3==4){
				assessor1_rating_a[0][2]=5.0;
				assessor1_rating_b[0][2]=7.0;
				assessor1_rating_c[0][2]=9.0;

				assessor1_rating_a[2][0]=(1.0/9.0);
				assessor1_rating_b[2][0]=(1.0/7.0);
				assessor1_rating_c[2][0]=(1.0/5.0);
				}
			if(c1c3==5){
				assessor1_rating_a[0][2]=7.0;
				assessor1_rating_b[0][2]=9.0;
				assessor1_rating_c[0][2]=9.0;

				assessor1_rating_a[2][0]=(1.0/9.0);
				assessor1_rating_b[2][0]=(1.0/9.0);
				assessor1_rating_c[2][0]=(1.0/7.0);
				}
			if(c1c4==1){
				assessor1_rating_a[0][3]=1.0;
				assessor1_rating_b[0][3]=1.0;
				assessor1_rating_c[0][3]=3.0;

				assessor1_rating_a[3][0]=(1.0/3.0);
				assessor1_rating_b[3][0]=1.0;
				assessor1_rating_c[3][0]=1.0;
				}
			if(c1c4==2){
				assessor1_rating_a[0][3]=1.0;
				assessor1_rating_b[0][3]=3.0;
				assessor1_rating_c[0][3]=5.0;

				assessor1_rating_a[3][0]=(1.0/5.0);
				assessor1_rating_b[3][0]=(1.0/3.0);
				assessor1_rating_c[3][0]=1.0;
				}
			if(c1c4==3){
				assessor1_rating_a[0][3]=3.0;
				assessor1_rating_b[0][3]=5.0;
				assessor1_rating_c[0][3]=7.0;

				assessor1_rating_a[3][0]=(1.0/7.0);
				assessor1_rating_b[3][0]=(1.0/5.0);
				assessor1_rating_c[3][0]=(1.0/3.0);
				}
			if(c1c4==4){
				assessor1_rating_a[0][3]=5.0;
				assessor1_rating_b[0][3]=7.0;
				assessor1_rating_c[0][3]=9.0;

				assessor1_rating_a[3][0]=(1.0/9.0);
				assessor1_rating_b[3][0]=(1.0/7.0);
				assessor1_rating_c[3][0]=(1.0/5.0);
				}
			if(c1c4==5){
				assessor1_rating_a[0][3]=7.0;
				assessor1_rating_b[0][3]=9.0;
				assessor1_rating_c[0][3]=9.0;

				assessor1_rating_a[3][0]=(1.0/9.0);
				assessor1_rating_b[3][0]=(1.0/9.0);
				assessor1_rating_c[3][0]=(1.0/7.0);
				}
			if(c1c5==1){
				assessor1_rating_a[0][4]=1.0;
				assessor1_rating_b[0][4]=1.0;
				assessor1_rating_c[0][4]=3.0;

				assessor1_rating_a[4][0]=(1.0/3.0);
				assessor1_rating_b[4][0]=1.0;
				assessor1_rating_c[4][0]=1.0;
				}
			if(c1c5==2){
				assessor1_rating_a[0][4]=1.0;
				assessor1_rating_b[0][4]=3.0;
				assessor1_rating_c[0][4]=5.0;

				assessor1_rating_a[4][0]=(1.0/5.0);
				assessor1_rating_b[4][0]=(1.0/3.0);
				assessor1_rating_c[4][0]=1.0;
				}
			if(c1c5==3){
				assessor1_rating_a[0][4]=3.0;
				assessor1_rating_b[0][4]=5.0;
				assessor1_rating_c[0][4]=7.0;

				assessor1_rating_a[4][0]=(1.0/7.0);
				assessor1_rating_b[4][0]=(1.0/5.0);
				assessor1_rating_c[4][0]=(1.0/3.0);
				}
			if(c1c5==4){
				assessor1_rating_a[0][4]=5.0;
				assessor1_rating_b[0][4]=7.0;
				assessor1_rating_c[0][4]=9.0;

				assessor1_rating_a[4][0]=(1.0/9.0);
				assessor1_rating_b[4][0]=(1.0/7.0);
				assessor1_rating_c[4][0]=(1.0/5.0);
				}
			if(c1c5==5){
				assessor1_rating_a[0][4]=7.0;
				assessor1_rating_b[0][4]=9.0;
				assessor1_rating_c[0][4]=9.0;

				assessor1_rating_a[4][0]=(1.0/9.0);
				assessor1_rating_b[4][0]=(1.0/9.0);
				assessor1_rating_c[4][0]=(1.0/7.0);
				}
			if(c2c3==1){
				assessor1_rating_a[1][2]=1.0;
				assessor1_rating_b[1][2]=1.0;
				assessor1_rating_c[1][2]=3.0;

				assessor1_rating_a[2][1]=(1.0/3.0);
				assessor1_rating_b[2][1]=1.0;
				assessor1_rating_c[2][1]=1.0;
				}
			if(c2c3==2){
				assessor1_rating_a[1][2]=1.0;
				assessor1_rating_b[1][2]=3.0;
				assessor1_rating_c[1][2]=5.0;

				assessor1_rating_a[2][1]=(1.0/5.0);
				assessor1_rating_b[2][1]=(1.0/3.0);
				assessor1_rating_c[2][1]=1.0;
				}
			if(c2c3==3){
				assessor1_rating_a[1][2]=3.0;
				assessor1_rating_b[1][2]=5.0;
				assessor1_rating_c[1][2]=7.0;

				assessor1_rating_a[2][1]=(1.0/7.0);
				assessor1_rating_b[2][1]=(1.0/5.0);
				assessor1_rating_c[2][1]=(1.0/3.0);
				}
			if(c2c3==4){
				assessor1_rating_a[1][2]=5.0;
				assessor1_rating_b[1][2]=7.0;
				assessor1_rating_c[1][2]=9.0;

				assessor1_rating_a[2][1]=(1.0/9.0);
				assessor1_rating_b[2][1]=(1.0/7.0);
				assessor1_rating_c[2][1]=(1.0/5.0);
				}
			if(c2c3==5){
				assessor1_rating_a[1][2]=7.0;
				assessor1_rating_b[1][2]=9.0;
				assessor1_rating_c[1][2]=9.0;

				assessor1_rating_a[2][1]=(1.0/9.0);
				assessor1_rating_b[2][1]=(1.0/9.0);
				assessor1_rating_c[2][1]=(1.0/7.0);
				}
			if(c2c4==1){
				assessor1_rating_a[1][3]=1.0;
				assessor1_rating_b[1][3]=1.0;
				assessor1_rating_c[1][3]=3.0;

				assessor1_rating_a[3][1]=(1.0/3.0);
				assessor1_rating_b[3][1]=1.0;
				assessor1_rating_c[3][1]=1.0;
				}
			if(c2c4==2){
				assessor1_rating_a[1][3]=1.0;
				assessor1_rating_b[1][3]=3.0;
				assessor1_rating_c[1][3]=5.0;

				assessor1_rating_a[3][1]=(1.0/5.0);
				assessor1_rating_b[3][1]=(1.0/3.0);
				assessor1_rating_c[3][1]=1.0;
				}
			if(c2c4==3){
				assessor1_rating_a[1][3]=3.0;
				assessor1_rating_b[1][3]=5.0;
				assessor1_rating_c[1][3]=7.0;

				assessor1_rating_a[3][1]=(1.0/7.0);
				assessor1_rating_b[3][1]=(1.0/5.0);
				assessor1_rating_c[3][1]=(1.0/3.0);
				}
			if(c2c4==4){
				assessor1_rating_a[1][3]=5.0;
				assessor1_rating_b[1][3]=7.0;
				assessor1_rating_c[1][3]=9.0;

				assessor1_rating_a[3][1]=(1.0/9.0);
				assessor1_rating_b[3][1]=(1.0/7.0);
				assessor1_rating_c[3][1]=(1.0/5.0);
				}
			if(c2c4==5){
				assessor1_rating_a[1][3]=7.0;
				assessor1_rating_b[1][3]=9.0;
				assessor1_rating_c[1][3]=9.0;

				assessor1_rating_a[3][1]=(1.0/7.0);
				assessor1_rating_b[3][1]=(1.0/9.0);
				assessor1_rating_c[3][1]=(1.0/9.0);
				}
			if(c2c5==1){
				assessor1_rating_a[1][4]=1.0;
				assessor1_rating_b[1][4]=1.0;
				assessor1_rating_c[1][4]=3.0;

				assessor1_rating_a[4][1]=(1.0/3.0);
				assessor1_rating_b[4][1]=1.0;
				assessor1_rating_c[4][1]=1.0;
				}
			if(c2c5==2){
				assessor1_rating_a[1][4]=1.0;
				assessor1_rating_b[1][4]=3.0;
				assessor1_rating_c[1][4]=5.0;

				assessor1_rating_a[4][1]=(1.0/5.0);
				assessor1_rating_b[4][1]=(1.0/3.0);
				assessor1_rating_c[4][1]=1.0;
				}
			if(c2c5==3){
				assessor1_rating_a[1][4]=3.0;
				assessor1_rating_b[1][4]=5.0;
				assessor1_rating_c[1][4]=7.0;

				assessor1_rating_a[4][1]=(1.0/7.0);
				assessor1_rating_b[4][1]=(1.0/5.0);
				assessor1_rating_c[4][1]=(1.0/3.0);
				}
			if(c2c5==4){
				assessor1_rating_a[1][4]=5.0;
				assessor1_rating_b[1][4]=7.0;
				assessor1_rating_c[1][4]=9.0;

				assessor1_rating_a[4][1]=(1.0/9.0);
				assessor1_rating_b[4][1]=(1.0/7.0);
				assessor1_rating_c[4][1]=(1.0/5.0);
				}
			if(c2c5==5){
				assessor1_rating_a[1][4]=7.0;
				assessor1_rating_b[1][4]=9.0;
				assessor1_rating_c[1][4]=9.0;

				assessor1_rating_a[4][1]=(1.0/9.0);
				assessor1_rating_b[4][1]=(1.0/9.0);
				assessor1_rating_c[4][1]=(1.0/7.0);
				}
			if(c3c4==1){
				assessor1_rating_a[2][3]=1.0;
				assessor1_rating_b[2][3]=1.0;
				assessor1_rating_c[2][3]=3.0;

				assessor1_rating_a[3][3]=(1.0/3.0);
				assessor1_rating_b[3][3]=1.0;
				assessor1_rating_c[3][3]=1.0;
				}
			if(c3c4==2){
				assessor1_rating_a[2][3]=1.0;
				assessor1_rating_b[2][3]=3.0;
				assessor1_rating_c[2][3]=5.0;

				assessor1_rating_a[3][2]=(1.0/5.0);
				assessor1_rating_b[3][2]=(1.0/3.0);
				assessor1_rating_c[3][2]=1.0;
				}
			if(c3c4==3){
				assessor1_rating_a[2][3]=3.0;
				assessor1_rating_b[2][3]=5.0;
				assessor1_rating_c[2][3]=7.0;

				assessor1_rating_a[3][2]=(1.0/7.0);
				assessor1_rating_b[3][2]=(1.0/5.0);
				assessor1_rating_c[3][2]=(1.0/3.0);
				}
			if(c3c4==4){
				assessor1_rating_a[2][3]=5.0;
				assessor1_rating_b[2][3]=7.0;
				assessor1_rating_c[2][3]=9.0;

				assessor1_rating_a[3][2]=(1.0/9.0);
				assessor1_rating_b[3][2]=(1.0/7.0);
				assessor1_rating_c[3][2]=(1.0/5.0);
				}
			if(c3c4==5){
				assessor1_rating_a[2][3]=7.0;
				assessor1_rating_b[2][3]=9.0;
				assessor1_rating_c[2][3]=9.0;

				assessor1_rating_a[3][2]=(1.0/9.0);
				assessor1_rating_b[3][2]=(1.0/9.0);
				assessor1_rating_c[3][2]=(1.0/7.0);
				}
			if(c3c5==1){
				assessor1_rating_a[2][4]=1.0;
				assessor1_rating_b[2][4]=1.0;
				assessor1_rating_c[2][4]=3.0;

				assessor1_rating_a[4][2]=(1.0/3.0);
				assessor1_rating_b[4][2]=1.0;
				assessor1_rating_c[4][2]=1.0;
				}
			if(c3c5==2){
				assessor1_rating_a[2][4]=1.0;
				assessor1_rating_b[2][4]=3.0;
				assessor1_rating_c[2][4]=5.0;

				assessor1_rating_a[4][2]=(1.0/5.0);
				assessor1_rating_b[4][2]=(1.0/3.0);
				assessor1_rating_c[4][2]=1.0;
				}
			if(c3c5==3){
				assessor1_rating_a[2][4]=3.0;
				assessor1_rating_b[2][4]=5.0;
				assessor1_rating_c[2][4]=7.0;

				assessor1_rating_a[4][2]=(1.0/7.0);
				assessor1_rating_b[4][2]=(1.0/5.0);
				assessor1_rating_c[4][2]=(1.0/3.0);
				}
			if(c3c5==4){
				assessor1_rating_a[2][4]=5.0;
				assessor1_rating_b[2][4]=7.0;
				assessor1_rating_c[2][4]=9.0;

				assessor1_rating_a[4][2]=(1.0/9.0);
				assessor1_rating_b[4][2]=(1.0/7.0);
				assessor1_rating_c[4][2]=(1.0/5.0);
				}
			if(c3c5==5){
				assessor1_rating_a[2][4]=7.0;
				assessor1_rating_b[2][4]=9.0;
				assessor1_rating_c[2][4]=9.0;

				assessor1_rating_a[4][2]=(1.0/9.0);
				assessor1_rating_b[4][2]=(1.0/9.0);
				assessor1_rating_c[4][2]=(1.0/7.0);
				}
			if(c4c5==1){
				assessor1_rating_a[3][4]=1.0;
				assessor1_rating_b[3][4]=1.0;
				assessor1_rating_c[3][4]=3.0;

				assessor1_rating_a[4][3]=(1.0/3.0);
				assessor1_rating_b[4][3]=1.0;
				assessor1_rating_c[4][3]=1.0;
				}
			if(c4c5==2){
				assessor1_rating_a[3][4]=1.0;
				assessor1_rating_b[3][4]=3.0;
				assessor1_rating_c[3][4]=5.0;

				assessor1_rating_a[4][3]=(1.0/5.0);
				assessor1_rating_b[4][3]=(1.0/3.0);
				assessor1_rating_c[4][3]=1.0;
				}
			if(c4c5==3){
				assessor1_rating_a[3][4]=3.0;
				assessor1_rating_b[3][4]=5.0;
				assessor1_rating_c[3][4]=7.0;

				assessor1_rating_a[4][3]=(1.0/7.0);
				assessor1_rating_b[4][3]=(1.0/5.0);
				assessor1_rating_c[4][3]=(1.0/3.0);
				}
			if(c4c5==4){
				assessor1_rating_a[3][4]=5.0;
				assessor1_rating_b[3][4]=7.0;
				assessor1_rating_c[3][4]=9.0;

				assessor1_rating_a[4][3]=(1.0/9.0);
				assessor1_rating_b[4][3]=(1.0/7.0);
				assessor1_rating_c[4][3]=(1.0/5.0);
				}
			if(c4c5==5){
				assessor1_rating_a[3][4]=7.0;
				assessor1_rating_b[3][4]=9.0;
				assessor1_rating_c[3][4]=9.0;

				assessor1_rating_a[4][3]=(1.0/9.0);
				assessor1_rating_b[4][3]=(1.0/9.0);
				assessor1_rating_c[4][3]=(1.0/7.0);
				}
		}
		else if (k==1)
		{
			if(c1c2==1){
				assessor2_rating_a[0][1]=1.0;
				assessor2_rating_b[0][1]=1.0;
				assessor2_rating_c[0][1]=3.0;

				assessor2_rating_a[1][0]=(1.0/3.0);
				assessor2_rating_b[1][0]=1.0;
				assessor2_rating_c[1][0]=1.0;
				}
			if(c1c2==2){
				assessor2_rating_a[0][1]=1.0;
				assessor2_rating_b[0][1]=3.0;
				assessor2_rating_c[0][1]=5.0;

				assessor2_rating_a[1][0]=(1.0/5.0);
				assessor2_rating_b[1][0]=(1.0/3.0);
				assessor2_rating_c[1][0]=1.0;
				}
			if(c1c2==3){
				assessor2_rating_a[0][1]=3.0;
				assessor2_rating_b[0][1]=5.0;
				assessor2_rating_c[0][1]=7.0;

				assessor2_rating_a[1][0]=(1.0/7.0);
				assessor2_rating_b[1][0]=(1.0/5.0);
				assessor2_rating_c[1][0]=(1.0/3.0);
				}
			if(c1c2==4){
				assessor2_rating_a[0][1]=5.0;
				assessor2_rating_b[0][1]=7.0;
				assessor2_rating_c[0][1]=9.0;

				assessor2_rating_a[1][0]=(1.0/9.0);
				assessor2_rating_b[1][0]=(1.0/7.0);
				assessor2_rating_c[1][0]=(1.0/5.0);
				}
			if(c1c2==5){
				assessor2_rating_a[0][1]=7.0;
				assessor2_rating_b[0][1]=9.0;
				assessor2_rating_c[0][1]=9.0;

				assessor2_rating_a[1][0]=(1.0/9.0);
				assessor2_rating_b[1][0]=(1.0/9.0);
				assessor2_rating_c[1][0]=(1.0/7.0);
				}
			if(c1c3==1){
				assessor2_rating_a[0][2]=1.0;
				assessor2_rating_b[0][2]=1.0;
				assessor2_rating_c[0][2]=3.0;

				assessor2_rating_a[2][0]=(1.0/3.0);
				assessor2_rating_b[2][0]=1.0;
				assessor2_rating_c[2][0]=1.0;
				}
			if(c1c3==2){
				assessor2_rating_a[0][2]=1.0;
				assessor2_rating_b[0][2]=3.0;
				assessor2_rating_c[0][2]=5.0;

				assessor2_rating_a[2][0]=(1.0/5.0);
				assessor2_rating_b[2][0]=(1.0/3.0);
				assessor2_rating_c[2][0]=1.0;
				}
			if(c1c3==3){
				assessor2_rating_a[0][2]=3.0;
				assessor2_rating_b[0][2]=5.0;
				assessor2_rating_c[0][2]=7.0;

				assessor2_rating_a[2][0]=(1.0/7.0);
				assessor2_rating_b[2][0]=(1.0/5.0);
				assessor2_rating_c[2][0]=(1.0/3.0);
				}
			if(c1c3==4){
				assessor2_rating_a[0][2]=5.0;
				assessor2_rating_b[0][2]=7.0;
				assessor2_rating_c[0][2]=9.0;

				assessor2_rating_a[2][0]=(1.0/9.0);
				assessor2_rating_b[2][0]=(1.0/7.0);
				assessor2_rating_c[2][0]=(1.0/5.0);
				}
			if(c1c3==5){
				assessor2_rating_a[0][2]=7.0;
				assessor2_rating_b[0][2]=9.0;
				assessor2_rating_c[0][2]=9.0;

				assessor2_rating_a[2][0]=(1.0/9.0);
				assessor2_rating_b[2][0]=(1.0/9.0);
				assessor2_rating_c[2][0]=(1.0/7.0);
				}
			if(c1c4==1){
				assessor2_rating_a[0][3]=1.0;
				assessor2_rating_b[0][3]=1.0;
				assessor2_rating_c[0][3]=3.0;

				assessor2_rating_a[3][0]=(1.0/3.0);
				assessor2_rating_b[3][0]=1.0;
				assessor2_rating_c[3][0]=1.0;
				}
			if(c1c4==2){
				assessor2_rating_a[0][3]=1.0;
				assessor2_rating_b[0][3]=3.0;
				assessor2_rating_c[0][3]=5.0;

				assessor2_rating_a[3][0]=(1.0/5.0);
				assessor2_rating_b[3][0]=(1.0/3.0);
				assessor2_rating_c[3][0]=1.0;
				}
			if(c1c4==3){
				assessor2_rating_a[0][3]=3.0;
				assessor2_rating_b[0][3]=5.0;
				assessor2_rating_c[0][3]=7.0;

				assessor2_rating_a[3][0]=(1.0/7.0);
				assessor2_rating_b[3][0]=(1.0/5.0);
				assessor2_rating_c[3][0]=(1.0/3.0);
				}
			if(c1c4==4){
				assessor2_rating_a[0][3]=5.0;
				assessor2_rating_b[0][3]=7.0;
				assessor2_rating_c[0][3]=9.0;

				assessor2_rating_a[3][0]=(1.0/9.0);
				assessor2_rating_b[3][0]=(1.0/7.0);
				assessor2_rating_c[3][0]=(1.0/5.0);
				}
			if(c1c4==5){
				assessor2_rating_a[0][3]=7.0;
				assessor2_rating_b[0][3]=9.0;
				assessor2_rating_c[0][3]=9.0;

				assessor2_rating_a[3][0]=(1.0/9.0);
				assessor2_rating_b[3][0]=(1.0/9.0);
				assessor2_rating_c[3][0]=(1.0/7.0);
				}
			if(c1c5==1){
				assessor2_rating_a[0][4]=1.0;
				assessor2_rating_b[0][4]=1.0;
				assessor2_rating_c[0][4]=3.0;

				assessor2_rating_a[4][0]=(1.0/3.0);
				assessor2_rating_b[4][0]=1.0;
				assessor2_rating_c[4][0]=1.0;
				}
			if(c1c5==2){
				assessor2_rating_a[0][4]=1.0;
				assessor2_rating_b[0][4]=3.0;
				assessor2_rating_c[0][4]=5.0;

				assessor2_rating_a[4][0]=(1.0/5.0);
				assessor2_rating_b[4][0]=(1.0/3.0);
				assessor2_rating_c[4][0]=1.0;
				}
			if(c1c5==3){
				assessor2_rating_a[0][4]=3.0;
				assessor2_rating_b[0][4]=5.0;
				assessor2_rating_c[0][4]=7.0;

				assessor2_rating_a[4][0]=(1.0/7.0);
				assessor2_rating_b[4][0]=(1.0/5.0);
				assessor2_rating_c[4][0]=(1.0/3.0);
				}
			if(c1c5==4){
				assessor2_rating_a[0][4]=5.0;
				assessor2_rating_b[0][4]=7.0;
				assessor2_rating_c[0][4]=9.0;

				assessor2_rating_a[4][0]=(1.0/9.0);
				assessor2_rating_b[4][0]=(1.0/7.0);
				assessor2_rating_c[4][0]=(1.0/5.0);
				}
			if(c1c5==5){
				assessor2_rating_a[0][4]=7.0;
				assessor2_rating_b[0][4]=9.0;
				assessor2_rating_c[0][4]=9.0;

				assessor2_rating_a[4][0]=(1.0/9.0);
				assessor2_rating_b[4][0]=(1.0/9.0);
				assessor2_rating_c[4][0]=(1.0/7.0);
				}
			if(c2c3==1){
				assessor2_rating_a[1][2]=1.0;
				assessor2_rating_b[1][2]=1.0;
				assessor2_rating_c[1][2]=3.0;

				assessor2_rating_a[2][1]=(1.0/3.0);
				assessor2_rating_b[2][1]=1.0;
				assessor2_rating_c[2][1]=1.0;
				}
			if(c2c3==2){
				assessor2_rating_a[1][2]=1.0;
				assessor2_rating_b[1][2]=3.0;
				assessor2_rating_c[1][2]=5.0;

				assessor2_rating_a[2][1]=(1.0/5.0);
				assessor2_rating_b[2][1]=(1.0/3.0);
				assessor2_rating_c[2][1]=1.0;
				}
			if(c2c3==3){
				assessor2_rating_a[1][2]=3.0;
				assessor2_rating_b[1][2]=5.0;
				assessor2_rating_c[1][2]=7.0;

				assessor2_rating_a[2][1]=(1.0/7.0);
				assessor2_rating_b[2][1]=(1.0/5.0);
				assessor2_rating_c[2][1]=(1.0/3.0);
				}
			if(c2c3==4){
				assessor2_rating_a[1][2]=5.0;
				assessor2_rating_b[1][2]=7.0;
				assessor2_rating_c[1][2]=9.0;

				assessor2_rating_a[2][1]=(1.0/9.0);
				assessor2_rating_b[2][1]=(1.0/7.0);
				assessor2_rating_c[2][1]=(1.0/5.0);
				}
			if(c2c3==5){
				assessor2_rating_a[1][2]=7.0;
				assessor2_rating_b[1][2]=9.0;
				assessor2_rating_c[1][2]=9.0;

				assessor2_rating_a[2][1]=(1.0/9.0);
				assessor2_rating_b[2][1]=(1.0/9.0);
				assessor2_rating_c[2][1]=(1.0/7.0);
				}
			if(c2c4==1){
				assessor2_rating_a[1][3]=1.0;
				assessor2_rating_b[1][3]=1.0;
				assessor2_rating_c[1][3]=3.0;

				assessor2_rating_a[3][1]=(1.0/3.0);
				assessor2_rating_b[3][1]=1.0;
				assessor2_rating_c[3][1]=1.0;
				}
			if(c2c4==2){
				assessor2_rating_a[1][3]=1.0;
				assessor2_rating_b[1][3]=3.0;
				assessor2_rating_c[1][3]=5.0;

				assessor2_rating_a[3][1]=(1.0/5.0);
				assessor2_rating_b[3][1]=(1.0/3.0);
				assessor2_rating_c[3][1]=1.0;
				}
			if(c2c4==3){
				assessor2_rating_a[1][3]=3.0;
				assessor2_rating_b[1][3]=5.0;
				assessor2_rating_c[1][3]=7.0;

				assessor2_rating_a[3][1]=(1.0/7.0);
				assessor2_rating_b[3][1]=(1.0/5.0);
				assessor2_rating_c[3][1]=(1.0/3.0);
				}
			if(c2c4==4){
				assessor2_rating_a[1][3]=5.0;
				assessor2_rating_b[1][3]=7.0;
				assessor2_rating_c[1][3]=9.0;

				assessor2_rating_a[3][1]=(1.0/9.0);
				assessor2_rating_b[3][1]=(1.0/7.0);
				assessor2_rating_c[3][1]=(1.0/5.0);
				}
			if(c2c4==5){
				assessor2_rating_a[1][3]=7.0;
				assessor2_rating_b[1][3]=9.0;
				assessor2_rating_c[1][3]=9.0;

				assessor2_rating_a[3][1]=(1.0/9.0);
				assessor2_rating_b[3][1]=(1.0/9.0);
				assessor2_rating_c[3][1]=(1.0/7.0);
				}
			if(c2c5==1){
				assessor2_rating_a[1][4]=1.0;
				assessor2_rating_b[1][4]=1.0;
				assessor2_rating_c[1][4]=3.0;

				assessor2_rating_a[4][1]=(1.0/3.0);
				assessor2_rating_b[4][1]=1.0;
				assessor2_rating_c[4][1]=1.0;
				}
			if(c2c5==2){
				assessor2_rating_a[1][4]=1.0;
				assessor2_rating_b[1][4]=3.0;
				assessor2_rating_c[1][4]=5.0;

				assessor2_rating_a[4][1]=(1.0/5.0);
				assessor2_rating_b[4][1]=(1.0/3.0);
				assessor2_rating_c[4][1]=1.0;
				}
			if(c2c5==3){
				assessor2_rating_a[1][4]=3.0;
				assessor2_rating_b[1][4]=5.0;
				assessor2_rating_c[1][4]=7.0;

				assessor2_rating_a[4][1]=(1.0/7.0);
				assessor2_rating_b[4][1]=(1.0/5.0);
				assessor2_rating_c[4][1]=(1.0/3.0);
				}
			if(c2c5==4){
				assessor2_rating_a[1][4]=5.0;
				assessor2_rating_b[1][4]=7.0;
				assessor2_rating_c[1][4]=9.0;

				assessor2_rating_a[4][1]=(1.0/9.0);
				assessor2_rating_b[4][1]=(1.0/7.0);
				assessor2_rating_c[4][1]=(1.0/5.0);
				}
			if(c2c5==5){
				assessor2_rating_a[1][4]=7.0;
				assessor2_rating_b[1][4]=9.0;
				assessor2_rating_c[1][4]=9.0;

				assessor2_rating_a[4][1]=(1.0/9.0);
				assessor2_rating_b[4][1]=(1.0/9.0);
				assessor2_rating_c[4][1]=(1.0/7.0);
				}
			if(c3c4==1){
				assessor2_rating_a[2][3]=1.0;
				assessor2_rating_b[2][3]=1.0;
				assessor2_rating_c[2][3]=3.0;

				assessor2_rating_a[3][3]=(1.0/3.0);
				assessor2_rating_b[3][3]=1.0;
				assessor2_rating_c[3][3]=1.0;
				}
			if(c3c4==2){
				assessor2_rating_a[2][3]=1.0;
				assessor2_rating_b[2][3]=3.0;
				assessor2_rating_c[2][3]=5.0;

				assessor2_rating_a[3][2]=(1.0/5.0);
				assessor2_rating_b[3][2]=(1.0/3.0);
				assessor2_rating_c[3][2]=1.0;
				}
			if(c3c4==3){
				assessor2_rating_a[2][3]=3.0;
				assessor2_rating_b[2][3]=5.0;
				assessor2_rating_c[2][3]=7.0;

				assessor2_rating_a[3][2]=(1.0/7.0);
				assessor2_rating_b[3][2]=(1.0/5.0);
				assessor2_rating_c[3][2]=(1.0/3.0);
				}
			if(c3c4==4){
				assessor2_rating_a[2][3]=5.0;
				assessor2_rating_b[2][3]=7.0;
				assessor2_rating_c[2][3]=9.0;

				assessor2_rating_a[3][2]=(1.0/9.0);
				assessor2_rating_b[3][2]=(1.0/7.0);
				assessor2_rating_c[3][2]=(1.0/5.0);
				}
			if(c3c4==5){
				assessor2_rating_a[2][3]=7.0;
				assessor2_rating_b[2][3]=9.0;
				assessor2_rating_c[2][3]=9.0;

				assessor2_rating_a[3][2]=(1.0/9.0);
				assessor2_rating_b[3][2]=(1.0/9.0);
				assessor2_rating_c[3][2]=(1.0/7.0);
				}
			if(c3c5==1){
				assessor2_rating_a[2][4]=1.0;
				assessor2_rating_b[2][4]=1.0;
				assessor2_rating_c[2][4]=3.0;

				assessor2_rating_a[4][2]=(1.0/3.0);
				assessor2_rating_b[4][2]=1.0;
				assessor2_rating_c[4][2]=1.0;
				}
			if(c3c5==2){
				assessor2_rating_a[2][4]=1.0;
				assessor2_rating_b[2][4]=3.0;
				assessor2_rating_c[2][4]=5.0;

				assessor2_rating_a[4][2]=(1.0/5.0);
				assessor2_rating_b[4][2]=(1.0/3.0);
				assessor2_rating_c[4][2]=1.0;
				}
			if(c3c5==3){
				assessor2_rating_a[2][4]=3.0;
				assessor2_rating_b[2][4]=5.0;
				assessor2_rating_c[2][4]=7.0;

				assessor2_rating_a[4][2]=(1.0/7.0);
				assessor2_rating_b[4][2]=(1.0/5.0);
				assessor2_rating_c[4][2]=(1.0/3.0);
				}
			if(c3c5==4){
				assessor2_rating_a[2][4]=5.0;
				assessor2_rating_b[2][4]=7.0;
				assessor2_rating_c[2][4]=9.0;

				assessor2_rating_a[4][2]=(1.0/9.0);
				assessor2_rating_b[4][2]=(1.0/7.0);
				assessor2_rating_c[4][2]=(1.0/5.0);
				}
			if(c3c5==5){
				assessor2_rating_a[2][4]=7.0;
				assessor2_rating_b[2][4]=9.0;
				assessor2_rating_c[2][4]=9.0;

				assessor2_rating_a[4][2]=(1.0/9.0);
				assessor2_rating_b[4][2]=(1.0/9.0);
				assessor2_rating_c[4][2]=(1.0/7.0);
				}
			if(c4c5==1){
				assessor2_rating_a[3][4]=1.0;
				assessor2_rating_b[3][4]=1.0;
				assessor2_rating_c[3][4]=3.0;

				assessor2_rating_a[4][3]=(1.0/3.0);
				assessor2_rating_b[4][3]=1.0;
				assessor2_rating_c[4][3]=1.0;
				}
			if(c4c5==2){
				assessor2_rating_a[3][4]=1.0;
				assessor2_rating_b[3][4]=3.0;
				assessor2_rating_c[3][4]=5.0;

				assessor2_rating_a[4][3]=(1.0/5.0);
				assessor2_rating_b[4][3]=(1.0/3.0);
				assessor2_rating_c[4][3]=1.0;
				}
			if(c4c5==3){
				assessor2_rating_a[3][4]=3.0;
				assessor2_rating_b[3][4]=5.0;
				assessor2_rating_c[3][4]=7.0;

				assessor2_rating_a[4][3]=(1.0/7.0);
				assessor2_rating_b[4][3]=(1.0/5.0);
				assessor2_rating_c[4][3]=(1.0/3.0);
				}
			if(c4c5==4){
				assessor2_rating_a[3][4]=5.0;
				assessor2_rating_b[3][4]=7.0;
				assessor2_rating_c[3][4]=9.0;

				assessor2_rating_a[4][3]=(1.0/9.0);
				assessor2_rating_b[4][3]=(1.0/7.0);
				assessor2_rating_c[4][3]=(1.0/5.0);
				}
			if(c4c5==5){
				assessor2_rating_a[3][4]=7.0;
				assessor2_rating_b[3][4]=9.0;
				assessor2_rating_c[3][4]=9.0;

				assessor2_rating_a[4][3]=(1.0/9.0);
				assessor2_rating_b[4][3]=(1.0/9.0);
				assessor2_rating_c[4][3]=(1.0/7.0);
				}
		}
		else
		{
			if(c1c2==1){
				assessor3_rating_a[0][1]=1.0;
				assessor3_rating_b[0][1]=1.0;
				assessor3_rating_c[0][1]=3.0;

				assessor3_rating_a[1][0]=(1.0/3.0);
				assessor3_rating_b[1][0]=1.0;
				assessor3_rating_c[1][0]=1.0;
				}
			if(c1c2==2){
				assessor3_rating_a[0][1]=1.0;
				assessor3_rating_b[0][1]=3.0;
				assessor3_rating_c[0][1]=5.0;

				assessor3_rating_a[1][0]=(1.0/5.0);
				assessor3_rating_b[1][0]=(1.0/3.0);
				assessor3_rating_c[1][0]=1.0;
				}
			if(c1c2==3){
				assessor3_rating_a[0][1]=3.0;
				assessor3_rating_b[0][1]=5.0;
				assessor3_rating_c[0][1]=7.0;

				assessor3_rating_a[1][0]=(1.0/7.0);
				assessor3_rating_b[1][0]=(1.0/5.0);
				assessor3_rating_c[1][0]=(1.0/3.0);
				}
			if(c1c2==4){
				assessor3_rating_a[0][1]=5.0;
				assessor3_rating_b[0][1]=7.0;
				assessor3_rating_c[0][1]=9.0;

				assessor3_rating_a[1][0]=(1.0/9.0);
				assessor3_rating_b[1][0]=(1.0/7.0);
				assessor3_rating_c[1][0]=(1.0/5.0);
				}
			if(c1c2==5){
				assessor3_rating_a[0][1]=7.0;
				assessor3_rating_b[0][1]=9.0;
				assessor3_rating_c[0][1]=9.0;

				assessor3_rating_a[1][0]=(1.0/9.0);
				assessor3_rating_b[1][0]=(1.0/9.0);
				assessor3_rating_c[1][0]=(1.0/7.0);
				}
			if(c1c3==1){
				assessor3_rating_a[0][2]=1.0;
				assessor3_rating_b[0][2]=1.0;
				assessor3_rating_c[0][2]=3.0;

				assessor3_rating_a[2][0]=(1.0/3.0);
				assessor3_rating_b[2][0]=1.0;
				assessor3_rating_c[2][0]=1.0;
				}
			if(c1c3==2){
				assessor3_rating_a[0][2]=1.0;
				assessor3_rating_b[0][2]=3.0;
				assessor3_rating_c[0][2]=5.0;

				assessor3_rating_a[2][0]=(1.0/5.0);
				assessor3_rating_b[2][0]=(1.0/3.0);
				assessor3_rating_c[2][0]=1.0;
				}
			if(c1c3==3){
				assessor3_rating_a[0][2]=3.0;
				assessor3_rating_b[0][2]=5.0;
				assessor3_rating_c[0][2]=7.0;

				assessor3_rating_a[2][0]=(1.0/7.0);
				assessor3_rating_b[2][0]=(1.0/5.0);
				assessor3_rating_c[2][0]=(1.0/3.0);
				}
			if(c1c3==4){
				assessor3_rating_a[0][2]=5.0;
				assessor3_rating_b[0][2]=7.0;
				assessor3_rating_c[0][2]=9.0;

				assessor3_rating_a[2][0]=(1.0/9.0);
				assessor3_rating_b[2][0]=(1.0/7.0);
				assessor3_rating_c[2][0]=(1.0/5.0);
				}
			if(c1c3==5){
				assessor3_rating_a[0][2]=7.0;
				assessor3_rating_b[0][2]=9.0;
				assessor3_rating_c[0][2]=9.0;

				assessor3_rating_a[2][0]=(1.0/9.0);
				assessor3_rating_b[2][0]=(1.0/9.0);
				assessor3_rating_c[2][0]=(1.0/7.0);
				}
			if(c1c4==1){
				assessor3_rating_a[0][3]=1.0;
				assessor3_rating_b[0][3]=1.0;
				assessor3_rating_c[0][3]=3.0;

				assessor3_rating_a[3][0]=(1.0/3.0);
				assessor3_rating_b[3][0]=1.0;
				assessor3_rating_c[3][0]=1.0;
				}
			if(c1c4==2){
				assessor3_rating_a[0][3]=1.0;
				assessor3_rating_b[0][3]=3.0;
				assessor3_rating_c[0][3]=5.0;

				assessor3_rating_a[3][0]=(1.0/5.0);
				assessor3_rating_b[3][0]=(1.0/3.0);
				assessor3_rating_c[3][0]=1.0;
				}
			if(c1c4==3){
				assessor3_rating_a[0][3]=3.0;
				assessor3_rating_b[0][3]=5.0;
				assessor3_rating_c[0][3]=7.0;

				assessor3_rating_a[3][0]=(1.0/7.0);
				assessor3_rating_b[3][0]=(1.0/5.0);
				assessor3_rating_c[3][0]=(1.0/3.0);
				}
			if(c1c4==4){
				assessor3_rating_a[0][3]=5.0;
				assessor3_rating_b[0][3]=7.0;
				assessor3_rating_c[0][3]=9.0;

				assessor3_rating_a[3][0]=(1.0/9.0);
				assessor3_rating_b[3][0]=(1.0/7.0);
				assessor3_rating_c[3][0]=(1.0/5.0);
				}
			if(c1c4==5){
				assessor3_rating_a[0][3]=7.0;
				assessor3_rating_b[0][3]=9.0;
				assessor3_rating_c[0][3]=9.0;

				assessor3_rating_a[3][0]=(1.0/9.0);
				assessor3_rating_b[3][0]=(1.0/9.0);
				assessor3_rating_c[3][0]=(1.0/7.0);
				}
			if(c1c5==1){
				assessor3_rating_a[0][4]=1.0;
				assessor3_rating_b[0][4]=1.0;
				assessor3_rating_c[0][4]=3.0;

				assessor3_rating_a[4][0]=(1.0/3.0);
				assessor3_rating_b[4][0]=1.0;
				assessor3_rating_c[4][0]=1.0;
				}
			if(c1c5==2){
				assessor3_rating_a[0][4]=1.0;
				assessor3_rating_b[0][4]=3.0;
				assessor3_rating_c[0][4]=5.0;

				assessor3_rating_a[4][0]=(1.0/5.0);
				assessor3_rating_b[4][0]=(1.0/3.0);
				assessor3_rating_c[4][0]=1.0;
				}
			if(c1c5==3){
				assessor3_rating_a[0][4]=3.0;
				assessor3_rating_b[0][4]=5.0;
				assessor3_rating_c[0][4]=7.0;

				assessor3_rating_a[4][0]=(1.0/7.0);
				assessor3_rating_b[4][0]=(1.0/5.0);
				assessor3_rating_c[4][0]=(1.0/3.0);
				}
			if(c1c5==4){
				assessor3_rating_a[0][4]=5.0;
				assessor3_rating_b[0][4]=7.0;
				assessor3_rating_c[0][4]=9.0;

				assessor3_rating_a[4][0]=(1.0/9.0);
				assessor3_rating_b[4][0]=(1.0/7.0);
				assessor3_rating_c[4][0]=(1.0/5.0);
				}
			if(c1c5==5){
				assessor3_rating_a[0][4]=7.0;
				assessor3_rating_b[0][4]=9.0;
				assessor3_rating_c[0][4]=9.0;

				assessor3_rating_a[4][0]=(1.0/9.0);
				assessor3_rating_b[4][0]=(1.0/9.0);
				assessor3_rating_c[4][0]=(1.0/7.0);
				}
			if(c2c3==1){
				assessor3_rating_a[1][2]=1.0;
				assessor3_rating_b[1][2]=1.0;
				assessor3_rating_c[1][2]=3.0;

				assessor3_rating_a[2][1]=(1.0/3.0);
				assessor3_rating_b[2][1]=1.0;
				assessor3_rating_c[2][1]=1.0;
				}
			if(c2c3==2){
				assessor3_rating_a[1][2]=1.0;
				assessor3_rating_b[1][2]=3.0;
				assessor3_rating_c[1][2]=5.0;

				assessor3_rating_a[2][1]=(1.0/5.0);
				assessor3_rating_b[2][1]=(1.0/3.0);
				assessor3_rating_c[2][1]=1.0;
				}
			if(c2c3==3){
				assessor3_rating_a[1][2]=3.0;
				assessor3_rating_b[1][2]=5.0;
				assessor3_rating_c[1][2]=7.0;

				assessor3_rating_a[2][1]=(1.0/7.0);
				assessor3_rating_b[2][1]=(1.0/5.0);
				assessor3_rating_c[2][1]=(1.0/3.0);
				}
			if(c2c3==4){
				assessor3_rating_a[1][2]=5.0;
				assessor3_rating_b[1][2]=7.0;
				assessor3_rating_c[1][2]=9.0;

				assessor3_rating_a[2][1]=(1.0/9.0);
				assessor3_rating_b[2][1]=(1.0/7.0);
				assessor3_rating_c[2][1]=(1.0/5.0);
				}
			if(c2c3==5){
				assessor3_rating_a[1][2]=7.0;
				assessor3_rating_b[1][2]=9.0;
				assessor3_rating_c[1][2]=9.0;

				assessor3_rating_a[2][1]=(1.0/9.0);
				assessor3_rating_b[2][1]=(1.0/9.0);
				assessor3_rating_c[2][1]=(1.0/7.0);
				}
			if(c2c4==1){
				assessor3_rating_a[1][3]=1.0;
				assessor3_rating_b[1][3]=1.0;
				assessor3_rating_c[1][3]=3.0;

				assessor3_rating_a[3][1]=(1.0/3.0);
				assessor3_rating_b[3][1]=1.0;
				assessor3_rating_c[3][1]=1.0;
				}
			if(c2c4==2){
				assessor3_rating_a[1][3]=1.0;
				assessor3_rating_b[1][3]=3.0;
				assessor3_rating_c[1][3]=5.0;

				assessor3_rating_a[3][1]=(1.0/5.0);
				assessor3_rating_b[3][1]=(1.0/3.0);
				assessor3_rating_c[3][1]=1.0;
				}
			if(c2c4==3){
				assessor3_rating_a[1][3]=3.0;
				assessor3_rating_b[1][3]=5.0;
				assessor3_rating_c[1][3]=7.0;

				assessor3_rating_a[3][1]=(1.0/7.0);
				assessor3_rating_b[3][1]=(1.0/5.0);
				assessor3_rating_c[3][1]=(1.0/3.0);
				}
			if(c2c4==4){
				assessor3_rating_a[1][3]=5.0;
				assessor3_rating_b[1][3]=7.0;
				assessor3_rating_c[1][3]=9.0;

				assessor3_rating_a[3][1]=(1.0/9.0);
				assessor3_rating_b[3][1]=(1.0/7.0);
				assessor3_rating_c[3][1]=(1.0/5.0);
				}
			if(c2c4==5){
				assessor3_rating_a[1][3]=7.0;
				assessor3_rating_b[1][3]=9.0;
				assessor3_rating_c[1][3]=9.0;

				assessor3_rating_a[3][1]=(1.0/9.0);
				assessor3_rating_b[3][1]=(1.0/9.0);
				assessor3_rating_c[3][1]=(1.0/7.0);
				}
			if(c2c5==1){
				assessor3_rating_a[1][4]=1.0;
				assessor3_rating_b[1][4]=1.0;
				assessor3_rating_c[1][4]=3.0;

				assessor3_rating_a[4][1]=(1.0/3.0);
				assessor3_rating_b[4][1]=1.0;
				assessor3_rating_c[4][1]=1.0;
				}
			if(c2c5==2){
				assessor3_rating_a[1][4]=1.0;
				assessor3_rating_b[1][4]=3.0;
				assessor3_rating_c[1][4]=5.0;

				assessor3_rating_a[4][1]=(1.0/5.0);
				assessor3_rating_b[4][1]=(1.0/3.0);
				assessor3_rating_c[4][1]=1.0;
				}
			if(c2c5==3){
				assessor3_rating_a[1][4]=3.0;
				assessor3_rating_b[1][4]=5.0;
				assessor3_rating_c[1][4]=7.0;

				assessor3_rating_a[4][1]=(1.0/7.0);
				assessor3_rating_b[4][1]=(1.0/5.0);
				assessor3_rating_c[4][1]=(1.0/3.0);
				}
			if(c2c5==4){
				assessor3_rating_a[1][4]=5.0;
				assessor3_rating_b[1][4]=7.0;
				assessor3_rating_c[1][4]=9.0;

				assessor3_rating_a[4][1]=(1.0/9.0);
				assessor3_rating_b[4][1]=(1.0/7.0);
				assessor3_rating_c[4][1]=(1.0/5.0);
				}
			if(c2c5==5){
				assessor3_rating_a[1][4]=7.0;
				assessor3_rating_b[1][4]=9.0;
				assessor3_rating_c[1][4]=9.0;

				assessor3_rating_a[4][1]=(1.0/9.0);
				assessor3_rating_b[4][1]=(1.0/9.0);
				assessor3_rating_c[4][1]=(1.0/7.0);
				}
			if(c3c4==1){
				assessor3_rating_a[2][3]=1.0;
				assessor3_rating_b[2][3]=1.0;
				assessor3_rating_c[2][3]=3.0;

				assessor3_rating_a[3][3]=(1.0/3.0);
				assessor3_rating_b[3][3]=1.0;
				assessor3_rating_c[3][3]=1.0;
				}
			if(c3c4==2){
				assessor3_rating_a[2][3]=1.0;
				assessor3_rating_b[2][3]=3.0;
				assessor3_rating_c[2][3]=5.0;

				assessor3_rating_a[3][2]=(1.0/5.0);
				assessor3_rating_b[3][2]=(1.0/3.0);
				assessor3_rating_c[3][2]=1.0;
				}
			if(c3c4==3){
				assessor3_rating_a[2][3]=3.0;
				assessor3_rating_b[2][3]=5.0;
				assessor3_rating_c[2][3]=7.0;

				assessor3_rating_a[3][2]=(1.0/7.0);
				assessor3_rating_b[3][2]=(1.0/5.0);
				assessor3_rating_c[3][2]=(1.0/3.0);
				}
			if(c3c4==4){
				assessor3_rating_a[2][3]=5.0;
				assessor3_rating_b[2][3]=7.0;
				assessor3_rating_c[2][3]=9.0;

				assessor3_rating_a[3][2]=(1.0/9.0);
				assessor3_rating_b[3][2]=(1.0/7.0);
				assessor3_rating_c[3][2]=(1.0/5.0);
				}
			if(c3c4==5){
				assessor3_rating_a[2][3]=7.0;
				assessor3_rating_b[2][3]=9.0;
				assessor3_rating_c[2][3]=9.0;

				assessor3_rating_a[3][2]=(1.0/9.0);
				assessor3_rating_b[3][2]=(1.0/9.0);
				assessor3_rating_c[3][2]=(1.0/7.0);
				}
			if(c3c5==1){
				assessor3_rating_a[2][4]=1.0;
				assessor3_rating_b[2][4]=1.0;
				assessor3_rating_c[2][4]=3.0;

				assessor3_rating_a[4][2]=(1.0/3.0);
				assessor3_rating_b[4][2]=1.0;
				assessor3_rating_c[4][2]=1.0;
				}
			if(c3c5==2){
				assessor3_rating_a[2][4]=1.0;
				assessor3_rating_b[2][4]=3.0;
				assessor3_rating_c[2][4]=5.0;

				assessor3_rating_a[4][2]=(1.0/5.0);
				assessor3_rating_b[4][2]=(1.0/3.0);
				assessor3_rating_c[4][2]=1.0;
				}
			if(c3c5==3){
				assessor3_rating_a[2][4]=3.0;
				assessor3_rating_b[2][4]=5.0;
				assessor3_rating_c[2][4]=7.0;

				assessor3_rating_a[4][2]=(1.0/7.0);
				assessor3_rating_b[4][2]=(1.0/5.0);
				assessor3_rating_c[4][2]=(1.0/3.0);
				}
			if(c3c5==4){
				assessor3_rating_a[2][4]=5.0;
				assessor3_rating_b[2][4]=7.0;
				assessor3_rating_c[2][4]=9.0;

				assessor3_rating_a[4][2]=(1.0/9.0);
				assessor3_rating_b[4][2]=(1.0/7.0);
				assessor3_rating_c[4][2]=(1.0/5.0);
				}
			if(c3c5==5){
				assessor3_rating_a[2][4]=7.0;
				assessor3_rating_b[2][4]=9.0;
				assessor3_rating_c[2][4]=9.0;

				assessor3_rating_a[4][2]=(1.0/9.0);
				assessor3_rating_b[4][2]=(1.0/9.0);
				assessor3_rating_c[4][2]=(1.0/7.0);
				}
			if(c4c5==1){
				assessor3_rating_a[3][4]=1.0;
				assessor3_rating_b[3][4]=1.0;
				assessor3_rating_c[3][4]=3.0;

				assessor3_rating_a[4][3]=(1.0/3.0);
				assessor3_rating_b[4][3]=1.0;
				assessor3_rating_c[4][3]=1.0;
				}
			if(c4c5==2){
				assessor3_rating_a[3][4]=1.0;
				assessor3_rating_b[3][4]=3.0;
				assessor3_rating_c[3][4]=5.0;

				assessor3_rating_a[4][3]=(1.0/5.0);
				assessor3_rating_b[4][3]=(1.0/3.0);
				assessor3_rating_c[4][3]=1.0;
				}
			if(c4c5==3){
				assessor3_rating_a[3][4]=3.0;
				assessor3_rating_b[3][4]=5.0;
				assessor3_rating_c[3][4]=7.0;

				assessor3_rating_a[4][3]=(1.0/7.0);
				assessor3_rating_b[4][3]=(1.0/5.0);
				assessor3_rating_c[4][3]=(1.0/3.0);
				}
			if(c4c5==4){
				assessor3_rating_a[3][4]=5.0;
				assessor3_rating_b[3][4]=7.0;
				assessor3_rating_c[3][4]=9.0;

				assessor3_rating_a[4][3]=(1.0/9.0);
				assessor3_rating_b[4][3]=(1.0/7.0);
				assessor3_rating_c[4][3]=(1.0/5.0);
				}
			if(c4c5==5){
				assessor3_rating_a[3][4]=7.0;
				assessor3_rating_b[3][4]=9.0;
				assessor3_rating_c[3][4]=9.0;

				assessor3_rating_a[4][3]=(1.0/9.0);
				assessor3_rating_b[4][3]=(1.0/9.0);
				assessor3_rating_c[4][3]=(1.0/7.0);
				}
		}
		printf("\nPress ENTER ...");getche();
	}
	//diagonal elements substitution
	assessor1_rating_a[0][0]=1.0;
	assessor1_rating_a[1][1]=1.0;
	assessor1_rating_a[2][2]=1.0;
	assessor1_rating_a[3][3]=1.0;
	assessor1_rating_a[4][4]=1.0;
	assessor1_rating_b[0][0]=1.0;
	assessor1_rating_b[1][1]=1.0;
	assessor1_rating_b[2][2]=1.0;
	assessor1_rating_b[3][3]=1.0;
	assessor1_rating_b[4][4]=1.0;
	assessor1_rating_c[0][0]=1.0;
	assessor1_rating_c[1][1]=1.0;
	assessor1_rating_c[2][2]=1.0;
	assessor1_rating_c[3][3]=1.0;
	assessor1_rating_c[4][4]=1.0;

	assessor2_rating_a[0][0]=1.0;
	assessor2_rating_a[1][1]=1.0;
	assessor2_rating_a[2][2]=1.0;
	assessor2_rating_a[3][3]=1.0;
	assessor2_rating_a[4][4]=1.0;
	assessor2_rating_b[0][0]=1.0;
	assessor2_rating_b[1][1]=1.0;
	assessor2_rating_b[2][2]=1.0;
	assessor2_rating_b[3][3]=1.0;
	assessor2_rating_b[4][4]=1.0;
	assessor2_rating_c[0][0]=1.0;
	assessor2_rating_c[1][1]=1.0;
	assessor2_rating_c[2][2]=1.0;
	assessor2_rating_c[3][3]=1.0;
	assessor2_rating_c[4][4]=1.0;

	assessor3_rating_a[0][0]=1.0;
	assessor3_rating_a[1][1]=1.0;
	assessor3_rating_a[2][2]=1.0;
	assessor3_rating_a[3][3]=1.0;
	assessor3_rating_a[4][4]=1.0;
	assessor3_rating_b[0][0]=1.0;
	assessor3_rating_b[1][1]=1.0;
	assessor3_rating_b[2][2]=1.0;
	assessor3_rating_b[3][3]=1.0;
	assessor3_rating_b[4][4]=1.0;
	assessor3_rating_c[0][0]=1.0;
	assessor3_rating_c[1][1]=1.0;
	assessor3_rating_c[2][2]=1.0;
	assessor3_rating_c[3][3]=1.0;
	assessor3_rating_c[4][4]=1.0;
	/*--- display three assessors ratings for decision criteria ---*/
	clrscr();
	printf("Assessor1: \n");
	for(i=0;i<5;i++)
	{
		for(j=0;j<5;j++)
		{
			printf("(%5.2f %5.2f %5.2f)",assessor1_rating_a[i][j],assessor1_rating_b[i][j],assessor1_rating_c[i][j]);
		}
		printf("\n");
	}
	printf("Press ENTER ...");
	getche();
	clrscr();
	printf("Assessor2: \n");
	for(i=0;i<5;i++)
	{
		for(j=0;j<5;j++)
		{
			printf("(%5.2f %5.2f %5.2f)",assessor2_rating_a[i][j],assessor2_rating_b[i][j],assessor2_rating_c[i][j]);
		}
		printf("\n");
	}
	printf("Press ENTER ...");
	getche();
	clrscr();
	printf("Assessor3: \n");
	for(i=0;i<5;i++)
	{
		for(j=0;j<5;j++)
		{
			printf("(%5.2f %5.2f %5.2f)",assessor3_rating_a[i][j],assessor3_rating_b[i][j],assessor3_rating_c[i][j]);
		}
		printf("\n");
	}
	printf("Press ENTER ...");
	getche();
	clrscr();
	/*------------------------------*/
	k=3;
	for(i=0;i<5;i++)
	{
		for(j=0;j<5;j++)
		{
			t=assessor1_rating_a[i][j]*assessor2_rating_a[i][j]*assessor3_rating_a[i][j];
			assessork_rating_a[i][j]=pow(t,0.33);//aggregated pair wise decision ratings
			t=assessor1_rating_b[i][j]*assessor2_rating_b[i][j]*assessor3_rating_b[i][j];
			assessork_rating_b[i][j]=pow(t,0.33);//aggregated pair wise decision ratings
			t=assessor1_rating_c[i][j]*assessor2_rating_c[i][j]*assessor3_rating_c[i][j];
			assessork_rating_c[i][j]=pow(t,0.33);//aggregated pair wise decision ratings
		}
	}
	for(i=0;i<5;i++)
	{
		t=1.0;
		for(j=0;j<5;j++)
		{
			t=t*assessork_rating_a[i][j];
			ej_a[j]=pow(t,0.2);
		}
		t=1.0;
		for(j=0;j<5;j++)
		{
			t=t*assessork_rating_b[i][j];
			ej_b[j]=pow(t,0.2);
		}
		t=1.0;
		for(j=0;j<5;j++)
		{
			t=t*assessork_rating_b[i][j];
			ej_c[j]=pow(t,0.2);
		}
	}

	sum=0.0;
	for(j=0;j<5;j++)
	{
		sum=sum+ej_a[j];
	}
	avg=sum/5;
	for(j=0;j<5;j++)
	{
		wj_a[j]=avg*ej_a[j];
		wj_a[j]=wj_a[j]/10;
	}
	sum=0.0;
	for(j=0;j<5;j++)
	{
		sum=sum+ej_b[j];
	}
	avg=sum/5;
	for(j=0;j<5;j++)
	{
		wj_b[j]=avg*ej_b[j];
		wj_b[j]=wj_b[j]/10;
	}
	sum=0.0;
	for(j=0;j<5;j++)
	{
		sum=sum+ej_c[j];
	}
	avg=sum/5;
	for(j=0;j<5;j++)
	{
		wj_c[j]=avg*ej_c[j];
		wj_c[j]=wj_c[j]/10;
	}
	clrscr();
	printf("Decision criteria with weight values ...\n");
	printf("\n");
	printf("[1]. On-time delivery: (%5.2f, %5.2f, %5.2f)\n",wj_a[0],wj_b[0],wj_c[0]);
	printf("[2]. Closeness of relationship with supplier: (%5.2f, %5.2f, %5.2f) \n",wj_a[1],wj_b[0],wj_c[0]);
	printf("[3]. Supplier product/service quality: (%5.2f, %5.2f, %5.2f)\n",wj_a[2],wj_b[2],wj_c[2]);
	printf("[4]. Supplier operational capability: (%5.2f, %5.2f, %5.2f)\n",wj_a[3],wj_b[3],wj_c[3]);
	printf("[5]. Price/cost: (%5.2f, %5.2f, %5.2f)\n",wj_a[4],wj_b[4],wj_c[4]);
	printf("\n");
	printf("Press any key to continue ...");
	getche();
	// ------------- end of Wj calculation --------------------- //



	// ------------- Bidders assessment and selection ---------- //
	clrscr();
	gotoxy(10,5);
	printf("Assessment ratings of bidders [3 decison makers]");
	gotoxy(10,8);
	printf("Press any key to continue ...");
	getche();

	n=numberofselectedbidders;
	clrscr();
	printf("Primarily selected bidders\n");
	for(i=0;i<n;i++)
	{
		printf("Bidder - %d\n",i+1);delay(100);
	}
	printf("\nAssessment rating for all bidders now starting ...");
	printf("\n");
	printf("Press any key to start ...");getche();

	clrscr();
	printf("Criteria: On-time delivery (C1)");
	printf("\n");
	printf("\n[1].Very Poor");delay(100);
	printf("\n[2].Poor");delay(100);
	printf("\n[3].Medium Poor");delay(100);
	printf("\n[4].Fair");delay(100);
	printf("\n[5].Medium Good");delay(100);
	printf("\n[6].Good");delay(100);
	printf("\n[7].Very Good");delay(100);
	printf("Rating value range :[1~7]\n");delay(100);

	for(i=0;i<n;i++)
	{
		printf("\nBidder - %d :",i+1);
		for(j=0;j<k;j++)
		{
			printf("\n  Assessor %d Rating:",j+1);
			//scanf("%d",&t_c1);
			t_c1=random(7)+1;
			printf(" %d",t_c1);
			delay(100);
			if(t_c1==1)
			{
				bidders_rating_c1_a[i][j]=0.0;
				bidders_rating_c1_b[i][j]=0.0;
				bidders_rating_c1_c[i][j]=1.0;
			}
			if(t_c1==2)
			{
				bidders_rating_c1_a[i][j]=0.0;
				bidders_rating_c1_b[i][j]=1.0;
				bidders_rating_c1_c[i][j]=3.0;
			}
			if(t_c1==3)
			{
				bidders_rating_c1_a[i][j]=1.0;
				bidders_rating_c1_b[i][j]=3.0;
				bidders_rating_c1_c[i][j]=5.0;
			}
			if(t_c1==4)
			{
				bidders_rating_c1_a[i][j]=3.0;
				bidders_rating_c1_b[i][j]=5.0;
				bidders_rating_c1_c[i][j]=7.0;
			}
			if(t_c1==5)
			{
				bidders_rating_c1_a[i][j]=5.0;
				bidders_rating_c1_b[i][j]=7.0;
				bidders_rating_c1_c[i][j]=9.0;
			}
			if(t_c1==6)
			{
				bidders_rating_c1_a[i][j]=7.0;
				bidders_rating_c1_b[i][j]=9.0;
				bidders_rating_c1_c[i][j]=10.0;
			}
			if(t_c1==7)
			{
				bidders_rating_c1_a[i][j]=9.0;
				bidders_rating_c1_b[i][j]=10.0;
				bidders_rating_c1_c[i][j]=10.0;
			}
		}
	}
	printf("\nPress ENTER ...");getche();

	clrscr();
	printf("Criteria: Closeness of relationship with supplier (C2)");
	printf("\n");
	printf("\n[1].Very Poor");delay(100);
	printf("\n[2].Poor");delay(100);
	printf("\n[3].Medium Poor");delay(100);
	printf("\n[4].Fair");delay(100);
	printf("\n[5].Medium Good");delay(100);
	printf("\n[6].Good");delay(100);
	printf("\n[7].Very Good");delay(100);
	printf("Rating value range :[1~7]\n");delay(100);

	for(i=0;i<n;i++)
	{
		printf("\nBidder - %d :",i+1);
		for(j=0;j<k;j++)
		{
			printf("\n  Assessor %d Rating:",j+1);
			//scanf("%d",&t_c2);
			t_c2=random(7)+1;
			printf(" %d",t_c2);
			delay(100);
			if(t_c2==1)
			{
				bidders_rating_c2_a[i][j]=0.0;
				bidders_rating_c2_b[i][j]=0.0;
				bidders_rating_c2_c[i][j]=1.0;
			}
			if(t_c2==2)
			{
				bidders_rating_c2_a[i][j]=0.0;
				bidders_rating_c2_b[i][j]=1.0;
				bidders_rating_c2_c[i][j]=3.0;
			}
			if(t_c2==3)
			{
				bidders_rating_c2_a[i][j]=1.0;
				bidders_rating_c2_b[i][j]=3.0;
				bidders_rating_c2_c[i][j]=5.0;
			}
			if(t_c2==4)
			{
				bidders_rating_c2_a[i][j]=3.0;
				bidders_rating_c2_b[i][j]=5.0;
				bidders_rating_c2_c[i][j]=7.0;
			}
			if(t_c2==5)
			{
				bidders_rating_c2_a[i][j]=5.0;
				bidders_rating_c2_b[i][j]=7.0;
				bidders_rating_c2_c[i][j]=9.0;
			}
			if(t_c2==6)
			{
				bidders_rating_c2_a[i][j]=7.0;
				bidders_rating_c2_b[i][j]=9.0;
				bidders_rating_c2_c[i][j]=10.0;
			}
			if(t_c2==7)
			{
				bidders_rating_c2_a[i][j]=9.0;
				bidders_rating_c2_b[i][j]=10.0;
				bidders_rating_c2_c[i][j]=10.0;
			}
		}
	}
	printf("\nPress ENTER ...");getche();

	clrscr();
	printf("Criteria: Supplier product/service quality (C3)");
	printf("\n");
	printf("\n[1].Very Poor");delay(100);
	printf("\n[2].Poor");delay(100);
	printf("\n[3].Medium Poor");delay(100);
	printf("\n[4].Fair");delay(100);
	printf("\n[5].Medium Good");delay(100);
	printf("\n[6].Good");delay(100);
	printf("\n[7].Very Good");delay(100);
	printf("Rating value range :[1~7]\n");delay(100);

	for(i=0;i<n;i++)
	{
		printf("\nBidder - %d :",i+1);
		for(j=0;j<k;j++)
		{
			printf("\n  Assessor %d Rating:",j+1);
			//scanf("%d",&t_c3);
			t_c3=random(7)+1;
			printf(" %d",t_c3);
			delay(100);
			if(t_c3==1)
			{
				bidders_rating_c3_a[i][j]=0.0;
				bidders_rating_c3_b[i][j]=0.0;
				bidders_rating_c3_c[i][j]=1.0;
			}
			if(t_c3==2)
			{
				bidders_rating_c3_a[i][j]=0.0;
				bidders_rating_c3_b[i][j]=1.0;
				bidders_rating_c3_c[i][j]=3.0;
			}
			if(t_c3==3)
			{
				bidders_rating_c3_a[i][j]=1.0;
				bidders_rating_c3_b[i][j]=3.0;
				bidders_rating_c3_c[i][j]=5.0;
			}
			if(t_c3==4)
			{
				bidders_rating_c3_a[i][j]=3.0;
				bidders_rating_c3_b[i][j]=5.0;
				bidders_rating_c3_c[i][j]=7.0;
			}
			if(t_c3==5)
			{
				bidders_rating_c3_a[i][j]=5.0;
				bidders_rating_c3_b[i][j]=7.0;
				bidders_rating_c3_c[i][j]=9.0;
			}
			if(t_c3==6)
			{
				bidders_rating_c3_a[i][j]=7.0;
				bidders_rating_c3_b[i][j]=9.0;
				bidders_rating_c3_c[i][j]=10.0;
			}
			if(t_c3==7)
			{
				bidders_rating_c3_a[i][j]=9.0;
				bidders_rating_c3_b[i][j]=10.0;
				bidders_rating_c3_c[i][j]=10.0;
			}
		}
	}
	printf("\nPress ENTER ...");getche();

	clrscr();
	printf("Criteria: Supplier operational capability (C4)");
	printf("\n");
	printf("\n[1].Very Poor");delay(100);
	printf("\n[2].Poor");delay(100);
	printf("\n[3].Medium Poor");delay(100);
	printf("\n[4].Fair");delay(100);
	printf("\n[5].Medium Good");delay(100);
	printf("\n[6].Good");delay(100);
	printf("\n[7].Very Good");delay(100);
	printf("Rating value range :[1~7]\n");delay(100);

	for(i=0;i<n;i++)
	{
		printf("\nBidder - %d :",i+1);
		for(j=0;j<k;j++)
		{
			printf("\n  Assessor %d Rating:",j+1);
			//scanf("%d",&t_c4);
			t_c4=random(7)+1;
			printf(" %d",t_c4);
			delay(100);
			if(t_c4==1)
			{
				bidders_rating_c4_a[i][j]=0.0;
				bidders_rating_c4_b[i][j]=0.0;
				bidders_rating_c4_c[i][j]=1.0;
			}
			if(t_c4==2)
			{
				bidders_rating_c4_a[i][j]=0.0;
				bidders_rating_c4_b[i][j]=1.0;
				bidders_rating_c4_c[i][j]=3.0;
			}
			if(t_c4==3)
			{
				bidders_rating_c4_a[i][j]=1.0;
				bidders_rating_c4_b[i][j]=3.0;
				bidders_rating_c4_c[i][j]=5.0;
			}
			if(t_c4==4)
			{
				bidders_rating_c4_a[i][j]=3.0;
				bidders_rating_c4_b[i][j]=5.0;
				bidders_rating_c4_c[i][j]=7.0;
			}
			if(t_c4==5)
			{
				bidders_rating_c4_a[i][j]=5.0;
				bidders_rating_c4_b[i][j]=7.0;
				bidders_rating_c4_c[i][j]=9.0;
			}
			if(t_c4==6)
			{
				bidders_rating_c4_a[i][j]=7.0;
				bidders_rating_c4_b[i][j]=9.0;
				bidders_rating_c4_c[i][j]=10.0;
			}
			if(t_c4==7)
			{
				bidders_rating_c4_a[i][j]=9.0;
				bidders_rating_c4_b[i][j]=10.0;
				bidders_rating_c4_c[i][j]=10.0;
			}
		}
	}
	printf("\nPress ENTER ...");getche();

	clrscr();
	printf("Criteria: Price/cost (C5)");
	printf("\n");
	printf("[1].Very Poor");delay(100);
	printf("\n[2].Poor");delay(100);
	printf("\n[3].Medium Poor");delay(100);
	printf("\n[4].Fair");delay(100);
	printf("\n[5].Medium Good");delay(100);
	printf("\n[6].Good");delay(100);
	printf("\n[7].Very Good");delay(100);
	printf("Rating value range :[1~5]");delay(100);

	for(i=0;i<n;i++)
	{
		printf("\nBidder - %d :",i+1);
		for(j=0;j<k;j++)
		{
			printf("\n  Assessor %d Rating:",j+1);
			//scanf("%d",&t_c5);
			t_c5=random(7)+1;
			printf(" %d",t_c5);
			delay(100);
			if(t_c5==1)
			{
				bidders_rating_c5_a[i][j]=0.0;
				bidders_rating_c5_b[i][j]=0.0;
				bidders_rating_c5_c[i][j]=1.0;
			}
			if(t_c5==2)
			{
				bidders_rating_c5_a[i][j]=0.0;
				bidders_rating_c5_b[i][j]=1.0;
				bidders_rating_c5_c[i][j]=3.0;
			}
			if(t_c5==3)
			{
				bidders_rating_c5_a[i][j]=1.0;
				bidders_rating_c5_b[i][j]=3.0;
				bidders_rating_c5_c[i][j]=5.0;
			}
			if(t_c5==4)
			{
				bidders_rating_c5_a[i][j]=3.0;
				bidders_rating_c5_b[i][j]=5.0;
				bidders_rating_c5_c[i][j]=7.0;
			}
			if(t_c5==5)
			{
				bidders_rating_c5_a[i][j]=5.0;
				bidders_rating_c5_b[i][j]=7.0;
				bidders_rating_c5_c[i][j]=9.0;
			}
			if(t_c5==6)
			{
				bidders_rating_c5_a[i][j]=7.0;
				bidders_rating_c5_b[i][j]=9.0;
				bidders_rating_c5_c[i][j]=10.0;
			}
			if(t_c5==7)
			{
				bidders_rating_c5_a[i][j]=9.0;
				bidders_rating_c5_b[i][j]=10.0;
				bidders_rating_c5_c[i][j]=10.0;
			}
		}
	}
	printf("\nPress ENTER ...");getche();

	//display the ratings
	clrscr();
	printf("C1 Ratings ...\n");
	for(i=0;i<n;i++)
	{
		printf("Bidder - %d ",i);
		for(j=0;j<k;j++)
		{
			printf("(%5.2f %5.2f %5.2f)",bidders_rating_c1_a[i][j],bidders_rating_c1_b[i][j],bidders_rating_c1_c[i][j]);
		}
		printf("\n");
	}
	//printf("Press ENTER ...")/getche();
	printf("\n");
	printf("C2 Ratings ...\n");
	for(i=0;i<n;i++)
	{
		printf("Bidder - %d ",i);
		for(j=0;j<k;j++)
		{
			printf("(%5.2f %5.2f %5.2f)",bidders_rating_c2_a[i][j],bidders_rating_c2_b[i][j],bidders_rating_c2_c[i][j]);
		}
		printf("\n");
	}
	//printf("Press ENTER ...");getche();
	printf("\n");
	printf("C3 Ratings ...\n");
	for(i=0;i<n;i++)
	{
		printf("Bidder - %d ",i);
		for(j=0;j<k;j++)
		{
			printf("(%5.2f %5.2f %5.2f)",bidders_rating_c3_a[i][j],bidders_rating_c3_b[i][j],bidders_rating_c3_c[i][j]);
		}
		printf("\n");
	}
	//printf("Press ENTER ...");getche();
	printf("\n");
	printf("C4 Ratings ...\n");
	for(i=0;i<n;i++)
	{
		printf("Bidder - %d ",i);
		for(j=0;j<k;j++)
		{
			printf("(%5.2f %5.2f %5.2f)",bidders_rating_c4_a[i][j],bidders_rating_c4_b[i][j],bidders_rating_c4_c[i][j]);
		}
		printf("\n");
	}
	//printf("Press ENTER ...");getche();
	printf("\n");
	printf("C5 Ratings ...\n");
	for(i=0;i<n;i++)
	{
		printf("Bidder - %d ",i+1);
		for(j=0;j<k;j++)
		{
			printf("(%5.2f %5.2f %5.2f)",bidders_rating_c5_a[i][j],bidders_rating_c5_b[i][j],bidders_rating_c5_c[i][j]);
		}
		printf("\n");
	}
	//printf("Press ENTER ...");getche();

	//aggreration
	//critieria C1
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c1_a[i][j];
	    }
	    bidders_rating_aggregated_a[i][0]=pow(t,0.33);
	    bidders_rating_aggregated_a[i][0]=bidders_rating_aggregated_a[i][0]/10;
	}
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c1_b[i][j];
	    }
	    bidders_rating_aggregated_b[i][0]=pow(t,0.33);
	    bidders_rating_aggregated_b[i][0]=bidders_rating_aggregated_b[i][0]/10;
	}
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c1_c[i][j];
	    }
	    bidders_rating_aggregated_c[i][0]=pow(t,0.33);
	    bidders_rating_aggregated_c[i][0]=bidders_rating_aggregated_c[i][0]/10;
	}
	//critieria C2
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c2_a[i][j];
	    }
	    bidders_rating_aggregated_a[i][1]=pow(t,0.33);
	    bidders_rating_aggregated_a[i][1]=bidders_rating_aggregated_a[i][1]/10;
	}
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c2_b[i][j];
	    }
	    bidders_rating_aggregated_b[i][1]=pow(t,0.33);
	    bidders_rating_aggregated_b[i][1]=bidders_rating_aggregated_b[i][1]/10;
	}
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c1_c[i][j];
	    }
	    bidders_rating_aggregated_c[i][1]=pow(t,0.33);
	    bidders_rating_aggregated_c[i][1]=bidders_rating_aggregated_c[i][1]/10;
	}
	//critieria C3
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c3_a[i][j];
	    }
	    bidders_rating_aggregated_a[i][2]=pow(t,0.33);
	    bidders_rating_aggregated_a[i][2]=bidders_rating_aggregated_a[i][2]/10;
	}
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c3_b[i][j];
	    }
	    bidders_rating_aggregated_b[i][2]=pow(t,0.33);
	    bidders_rating_aggregated_b[i][2]=bidders_rating_aggregated_b[i][2]/10;
	}
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c1_c[i][j];
	    }
	    bidders_rating_aggregated_c[i][2]=pow(t,0.33);
	    bidders_rating_aggregated_c[i][2]=bidders_rating_aggregated_c[i][2]/10;
	}
	//critieria C4
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c4_a[i][j];
	    }
	    bidders_rating_aggregated_a[i][3]=pow(t,0.33);
	    bidders_rating_aggregated_a[i][3]=bidders_rating_aggregated_a[i][3]/10;
	}
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c4_b[i][j];
	    }
	    bidders_rating_aggregated_b[i][3]=pow(t,0.33);
	    bidders_rating_aggregated_b[i][3]=bidders_rating_aggregated_b[i][3]/10;
	}
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c4_c[i][j];
	    }
	    bidders_rating_aggregated_c[i][3]=pow(t,0.33);
	    bidders_rating_aggregated_c[i][3]=bidders_rating_aggregated_c[i][3]/10;
	}
	//critieria C5
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c5_a[i][j];
	    }
	    bidders_rating_aggregated_a[i][4]=pow(t,0.33);
	    bidders_rating_aggregated_a[i][4]=bidders_rating_aggregated_a[i][4]/10;
	}
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c5_b[i][j];
	    }
	    bidders_rating_aggregated_b[i][4]=pow(t,0.33);
	    bidders_rating_aggregated_b[i][4]=bidders_rating_aggregated_b[i][4]/10;
	}
	for(i=0;i<n;i++)
	{
	    t=1.0;
	    for(j=0;j<k;j++)
	    {
		t=t*bidders_rating_c1_c[i][j];
	    }
	    bidders_rating_aggregated_c[i][4]=pow(t,0.33);
	    bidders_rating_aggregated_c[i][4]=bidders_rating_aggregated_c[i][4]/10;
	}

	//display aggregated matrix
	clrscr();
	printf("\nData being aggregated ...");
	printf("\n");
	for(i=0;i<n;i++)
	{
		for(j=0;j<5;j++)
		{
			printf("(%5.2f,%5.2f,%5.2f)",bidders_rating_aggregated_a[i][j],bidders_rating_aggregated_b[i][j],bidders_rating_aggregated_c[i][j]);
			delay(100);
		}
		printf("\n");
	}
	//printf("Press ENTER ...");getche();
	//r matrix computation
	clrscr();
	printf("Data being normalized ...");
	printf("\n");
	for(i=0;i<n;i++)
	{
		for(j=0;j<5;j++)
		{
			r_matrix_a[i][j]=bidders_rating_aggregated_a[i][j]/bidders_rating_aggregated_c[i][j];
			r_matrix_b[i][j]=bidders_rating_aggregated_b[i][j]/bidders_rating_aggregated_c[i][j];
			r_matrix_c[i][j]=bidders_rating_aggregated_c[i][j]/bidders_rating_aggregated_c[i][j];
			printf("(%5.2f,%5.2f,%5.2f) ",r_matrix_a[i][j],r_matrix_b[i][j],r_matrix_c[i][j]);
			delay(100);
		}
		printf("\n");
	}
	//printf("\nPress ENTER ...");getche();
	//finding r+ and r-
	r_max_a=-100.0;
	for(i=0;i<n;i++)
	{
		for(j=0;j<5;j++)
		{
		       if(bidders_rating_aggregated_a[i][j]>r_max_a)
		       {
				r_max_a=bidders_rating_aggregated_a[i][j];
				r_max_b=bidders_rating_aggregated_b[i][j];
				r_max_c=bidders_rating_aggregated_c[i][j];
		       }
		}
	}

	printf("\nRmax = (%5.2f,%5.2f,%5.2f)",r_max_a,r_max_b,r_max_c);

	r_min_a=100.0;
	for(i=0;i<n;i++)
	{
		for(j=0;j<5;j++)
		{
		       if(bidders_rating_aggregated_a[i][j]<r_min_a)
		       {
				r_min_a=bidders_rating_aggregated_a[i][j];
				r_min_b=bidders_rating_aggregated_b[i][j];
				r_min_c=bidders_rating_aggregated_c[i][j];
		       }
		}
	}
	printf("\nRmin = (%5.2f,%5.2f,%5.2f)",r_min_a,r_min_b,r_min_c);
	delay(300);

	// Di+ and Di- computations
	clrscr();
	printf("Di+ computation ...\n");
	for(i=0;i<n;i++)
	{
		for(j=0;j<5;j++)
		{
			t=abs(r_max_a-r_matrix_a[i][j]);
			t=t*wj_a[j];
			dplus_matrix_a[i][j]=t;

			t=abs(r_max_b-r_matrix_b[i][j]);
			t=t*wj_b[j];
			dplus_matrix_b[i][j]=t;

			t=abs(r_max_c-r_matrix_c[i][j]);
			t=t*wj_c[j];
			dplus_matrix_c[i][j]=t;
			printf("(%5.2f %5.2f %5.2f)",dplus_matrix_a[i][j],dplus_matrix_b[i][j],dplus_matrix_c[i][j]);
			delay(100);
		}
		printf("\n");
	}

	clrscr();
	printf("Di- computation ...\n");
	for(i=0;i<n;i++)
	{
		for(j=0;j<5;j++)
		{
			t=abs(r_min_a-r_matrix_a[i][j]);
			t=t*wj_a[j];
			dminus_matrix_a[i][j]=t;

			t=abs(r_min_b-r_matrix_b[i][j]);
			t=t*wj_b[j];
			dminus_matrix_b[i][j]=t;

			t=abs(r_min_c-r_matrix_c[i][j]);
			t=t*wj_c[j];
			dminus_matrix_c[i][j]=t;

			printf("(%5.2f %5.2f %5.2f)",dminus_matrix_a[i][j],dminus_matrix_b[i][j],dminus_matrix_c[i][j]);
			delay(100);
		}
		printf("\n");
	}

	//Computation of ranking values
	clrscr();
	printf("\n");
	printf("D+ values ...");
	for(i=0;i<n;i++)
	{
		ta=0.0;
		tb=0.0;
		tc=0.0;
		for(j=0;j<5;j++)
		{
			ta=ta+dplus_matrix_a[i][j];
			tb=tb+dplus_matrix_b[i][j];
			tc=tc+dplus_matrix_c[i][j];
		}
		dplus_a[i]=ta;
		dplus_b[i]=tb;
		dplus_c[i]=tc;
		printf("(%5.2f, %5.2f, %5.2f)",dplus_a[i],dplus_b[i],dplus_c[i]);
	}
	printf("\n");
	printf("D- values ...");
	for(i=0;i<n;i++)
	{
		ta=0.0;
		tb=0.0;
		tc=0.0;
		for(j=0;j<5;j++)
		{
			ta=ta+dminus_matrix_a[i][j];
			tb=tb+dminus_matrix_b[i][j];
			tc=tc+dminus_matrix_c[i][j];
		}
		dminus_a[i]=ta;
		dminus_b[i]=tb;
		dminus_c[i]=tc;
		printf("(%5.2f, %5.2f, %5.2f)",dminus_a[i],dminus_b[i],dminus_c[i]);
	}
	printf("\n");
	printf("Ci values ...");
	printf("\n");
	for(i=0;i<n;i++)
	{
		ta=(dplus_a[i]+dminus_a[i]);
		if(ta==0.00)ta=0.0001;
		ci_a[i]=(dminus_a[i]/ta);

		tb=(dplus_b[i]+dminus_b[i]);
		if(tb==0.00)tb=0.0001;
		ci_b[i]=(dminus_b[i]/tb);

		tc=(dplus_b[i]+dminus_b[i]);
		if(tc==0.00)tc=0.0001;
		ci_b[i]=(dminus_b[i]/tc);
		printf("(%5.2f %5.2f %5.2f) ",ci_a[i],ci_b[i],ci_c[i]);
	}
	printf("\n");
	printf("CCi values ...");
	printf("\n");
	for(i=0;i<n;i++)
	{
		cci[i]=(ci_a[i]+(4.0*ci_b[i])+ci_c[i])/6.0;
		printf("%10.9f; ",cci[i]);
	}
	cci_max=-0.0;
	for(i=0;i<n;i++)
	{
		if(cci[i]>cci_max){cci_max=cci[i];}
	}
	printf("\nCmax = %10.9f",cci_max);
	cci_min=11.0;
	for(i=0;i<n;i++)
	{
		if(cci[i]<cci_min){cci_min=cci[i];}
	}
	printf("\nCmin = %10.9f",cci_min);
	for(i=0;i<n;i++)
	{
		ri[i]=(cci[i]-cci_min)/(cci_max-cci_min);
	}
	printf("\n");
	printf("Bidders Ranking Values ...");
	printf("\n");
	for(i=0;i<n;i++)
	{
		printf("Bidder [%d] : %10.9f",i+1,ri[i]);
		printf("\n");
		delay(100);
	}
	t=-1.0;
	int selected_bidder;
	for(i=0;i<n;i++)
	{
		if(ri[i]>t){
			t=ri[i];
			selected_bidder=i;
			}
	}
	clrscr();
	printf("Selected Supplier : Bidder - %d",selected_bidder+1);

	printf("\nPlace order to Bidder %d",selected_bidder+1);
	printf("\n");
	printf("Press any to Return ...");

	getche();
	main();
}
void maturity_identifier()
{

       int n;//matrix size
       int row, col;
       float fmcdm[20][20],normalized[20][20];
       float fprimex[20];
       int maxval;
       float tmin;
       float max_val;
       float mv_customer;
       float mv_organization;
       float mv_policy;
       float mv_process;
       float mv_staff;
       float mv_tools;
       float mv_value;
       float mv_vendor;
       float mv;

       clrscr();
       printf("This program computes value of Procurement Maturity");
       delay(500);
       printf("\n");
       printf("Auto generating the Assessor's ratings ... ");
       delay(500);
       // --- CUSTOMER ---- //
       // input matrix
       printf("\n");
       printf("CUSTOMER: Determinants - ENG, PIS, RMG, STF, SRT");
       n=5;
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
		     if(row==col){fmcdm[row][col]=1.0;}
		     else{
			//printf("Cell [%d, %d] :",row+1,col+1);
			//scanf("%f",&fmcdm[row][col]);
			fmcdm[row][col]=(random(9)+1)*1.0;
			}
		}
       }
       // display the matrix data
       //clrscr();
       printf("\n");
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f ",fmcdm[row][col]);
		}
		printf("\n");
       }
       printf("\n");
       printf("---------------------------");
       printf("\n");
       printf("Normalizing data ...");
       printf("\n");
       //getche();
       // normalization of input matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			maxval=max(fmcdm[row][col],fmcdm[col][row]);
			normalized[row][col]=fmcdm[row][col]/maxval;
		}
       }
       // display normalized matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f  ",normalized[row][col]);
		}
		printf("\n");
       }
       printf("Press any key to continue ...");
       getche();
       // computing minimum of each row
       for(row=0;row<=(n-1);row++)
       {
		tmin=1000.0;
		for(col=0;col<=(n-1);col++)
		{
			if(normalized[row][col]<tmin){tmin=normalized[row][col];}
		}
		fprimex[row]=tmin;
		//printf("\n");
       }
       // displaying fprimex row matrix
       printf("\n");

       for(row=0;row<=(n-1);row++)
       {
		printf("%3.2f ",fprimex[row]);
       }
       printf("\n");
       printf("Press any key to continue ...");
       getche();

       printf("\n");
       max_val=0.0;
       for(row=0;row<=(n-1);row++)
       {
		if(fprimex[row]>max_val){max_val=fprimex[row];}
       }
       printf("Highest maturity found: %3.2f",max_val);
       mv_customer=max_val;
       getche();

       //------ ORGANIZATION -----//

       // input matrix
       printf("\n");
       printf("ORGANIZATION: Determinants - BPC, BPN, EXS, MSN, SPN, STR, VSN");
       n=7;
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
		     if(row==col){fmcdm[row][col]=1.0;}
		     else{
			//printf("Cell [%d, %d] :",row+1,col+1);
			//scanf("%f",&fmcdm[row][col]);
			fmcdm[row][col]=(random(9)+1)*1.0;
		     }
		}
       }
       // display the matrix data
       //clrscr();
       printf("\n");
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f ",fmcdm[row][col]);
		}
		printf("\n");
       }
       printf("\n");
       printf("---------------------------");
       printf("\n");
       printf("Normalizing data ...");
       printf("\n");
       //getche();
       // normalization of input matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			maxval=max(fmcdm[row][col],fmcdm[col][row]);
			normalized[row][col]=fmcdm[row][col]/maxval;
		}
       }
       // display normalized matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f  ",normalized[row][col]);
		}
		printf("\n");
       }
       printf("Press any key to continue ...");
       getche();
       // computing minimum of each row
       for(row=0;row<=(n-1);row++)
       {
		tmin=1000.0;
		for(col=0;col<=(n-1);col++)
		{
			if(normalized[row][col]<tmin){tmin=normalized[row][col];}
		}
		fprimex[row]=tmin;
		//printf("\n");
       }
       // displaying fprimex row matrix
       printf("\n");

       for(row=0;row<=(n-1);row++)
       {
		printf("%3.2f ",fprimex[row]);
       }
       printf("\n");
       printf("Press any key to continue ...");
       getche();

       printf("\n");
       max_val=0.0;
       for(row=0;row<=(n-1);row++)
       {
		if(fprimex[row]>max_val){max_val=fprimex[row];}
       }
       printf("Highest maturity found: %3.2f",max_val);
       mv_organization=max_val;
       getche();
       //------ POLICY -----//

       // input matrix
       printf("\n");
       printf("POLICY: Determinants - AUL, BCP, DSP, PAT, PPY, PSD, RRN");
       n=7;
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
		     if(row==col){fmcdm[row][col]=1.0;}
		     else{
			//printf("Cell [%d, %d] :",row+1,col+1);
			//scanf("%f",&fmcdm[row][col]);
			fmcdm[row][col]=(random(9)+1)*1.0;
		     }
		}
       }
       // display the matrix data
       //clrscr();
       printf("\n");
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f ",fmcdm[row][col]);
		}
		printf("\n");
       }
       printf("\n");
       printf("---------------------------");
       printf("\n");
       printf("Normalizing data ...");
       printf("\n");
       //getche();
       // normalization of input matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			maxval=max(fmcdm[row][col],fmcdm[col][row]);
			normalized[row][col]=fmcdm[row][col]/maxval;
		}
       }
       // display normalized matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f  ",normalized[row][col]);
		}
		printf("\n");
       }
       printf("Press any key to continue ...");
       printf("Normalizing data ...");
       printf("\n");
       //getche();
       // computing minimum of each row
       for(row=0;row<=(n-1);row++)
       {
		tmin=1000.0;
		for(col=0;col<=(n-1);col++)
		{
			if(normalized[row][col]<tmin){tmin=normalized[row][col];}
		}
		fprimex[row]=tmin;
		//printf("\n");
       }
       // displaying fprimex row matrix
       printf("\n");

       for(row=0;row<=(n-1);row++)
       {
		printf("%3.2f ",fprimex[row]);
       }
       printf("\n");
       printf("Press any key to continue ...");
       getche();

       printf("\n");
       max_val=0.0;
       for(row=0;row<=(n-1);row++)
       {
		if(fprimex[row]>max_val){max_val=fprimex[row];}
       }
       printf("Highest maturity found: %3.2f",max_val);
       mv_policy=max_val;
       getche();
       //------ PROCESS -----//

       // input matrix
       printf("\n");
       printf("PROCESS: Determinants - AUD, CBP, CRP, FRC, NGP, POG, SPL");
       n=7;
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
		     if(row==col){fmcdm[row][col]=1.0;}
		     else{
			//printf("Cell [%d, %d] :",row+1,col+1);
			//scanf("%f",&fmcdm[row][col]);
			fmcdm[row][col]=(random(9)+1)*1.0;
		     }
		}
       }
       // display the matrix data
       //clrscr();
       printf("\n");
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f ",fmcdm[row][col]);
		}
		printf("\n");
       }
       printf("\n");
       printf("---------------------------");
       printf("\n");
       printf("Normalizing data ...");
       printf("\n");
       //getche();
       // normalization of input matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			maxval=max(fmcdm[row][col],fmcdm[col][row]);
			normalized[row][col]=fmcdm[row][col]/maxval;
		}
       }
       // display normalized matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f  ",normalized[row][col]);
		}
		printf("\n");
       }
       printf("Press any key to continue ...");
       getche();
       // computing minimum of each row
       for(row=0;row<=(n-1);row++)
       {
		tmin=1000.0;
		for(col=0;col<=(n-1);col++)
		{
			if(normalized[row][col]<tmin){tmin=normalized[row][col];}
		}
		fprimex[row]=tmin;
		//printf("\n");
       }
       // displaying fprimex row matrix
       printf("\n");

       for(row=0;row<=(n-1);row++)
       {
		printf("%3.2f ",fprimex[row]);
       }
       printf("\n");
       printf("Press any key to continue ...");
       getche();

       printf("\n");
       max_val=0.0;
       for(row=0;row<=(n-1);row++)
       {
		if(fprimex[row]>max_val){max_val=fprimex[row];}
       }
       printf("Highest maturity found: %3.2f",max_val);
       mv_process=max_val;
       getche();
       //------ STAFF -----//

       // input matrix
       printf("\n");
       printf("STAFF: Determinants - CRT, CTR, CEG, EEG, JQF, MPG, PFO, PRT, TRP");
       n=9;
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
		     if(row==col){fmcdm[row][col]=1.0;}
		     else{
			//printf("Cell [%d, %d] :",row+1,col+1);
			//scanf("%f",&fmcdm[row][col]);
			fmcdm[row][col]=(random(9)+1)*1.0;
		     }
		}
       }
       // display the matrix data
       //clrscr();
       printf("\n");
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f ",fmcdm[row][col]);
		}
		printf("\n");
       }
       printf("\n");
       printf("---------------------------");
       printf("\n");
       printf("Normalizing data ...");
       printf("\n");
       //getche();
       // normalization of input matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			maxval=max(fmcdm[row][col],fmcdm[col][row]);
			normalized[row][col]=fmcdm[row][col]/maxval;
		}
       }
       // display normalized matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f  ",normalized[row][col]);
		}
		printf("\n");
       }
       printf("Press any key to continue ...");
       getche();
       // computing minimum of each row
       for(row=0;row<=(n-1);row++)
       {
		tmin=1000.0;
		for(col=0;col<=(n-1);col++)
		{
			if(normalized[row][col]<tmin){tmin=normalized[row][col];}
		}
		fprimex[row]=tmin;
		//printf("\n");
       }
       // displaying fprimex row matrix
       printf("\n");

       for(row=0;row<=(n-1);row++)
       {
		printf("%3.2f ",fprimex[row]);
       }
       printf("\n");
       printf("Press any key to continue ...");
       getche();

       printf("\n");
       max_val=0.0;
       for(row=0;row<=(n-1);row++)
       {
		if(fprimex[row]>max_val){max_val=fprimex[row];}
       }
       printf("Highest maturity found: %3.2f",max_val);
       mv_staff=max_val;
       getche();

       //------ TOOLS -----//

       // input matrix
       printf("\n");
       printf("TOOLS: Determinants - CWA, CSS, CMS, CTL, RFX, EXW, PCD, PPO, RQS, RVA, RFT, TPR, VPS, VRM");
       n=14;
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
		     if(row==col){fmcdm[row][col]=1.0;}
		     else{
			//printf("Cell [%d, %d] :",row+1,col+1);
			//scanf("%f",&fmcdm[row][col]);
			fmcdm[row][col]=(random(9)+1)*1.0;
		     }
		}
       }
       // display the matrix data
       //clrscr();
       printf("\n");
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f ",fmcdm[row][col]);
		}
		printf("\n");
       }
       printf("\n");
       printf("---------------------------");
       printf("\n");
       printf("Normalizing data ...");
       printf("\n");
       //getche();
       // normalization of input matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			maxval=max(fmcdm[row][col],fmcdm[col][row]);
			normalized[row][col]=fmcdm[row][col]/maxval;
		}
       }
       // display normalized matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f  ",normalized[row][col]);
		}
		printf("\n");
       }
       printf("Press any key to continue ...");
       getche();
       // computing minimum of each row
       for(row=0;row<=(n-1);row++)
       {
		tmin=1000.0;
		for(col=0;col<=(n-1);col++)
		{
			if(normalized[row][col]<tmin){tmin=normalized[row][col];}
		}
		fprimex[row]=tmin;
		//printf("\n");
       }
       // displaying fprimex row matrix
       printf("\n");

       for(row=0;row<=(n-1);row++)
       {
		printf("%3.2f ",fprimex[row]);
       }
       printf("\n");
       printf("Press any key to continue ...");
       getche();

       printf("\n");
       max_val=0.0;
       for(row=0;row<=(n-1);row++)
       {
		if(fprimex[row]>max_val){max_val=fprimex[row];}
       }
       printf("Highest maturity found: %3.2f",max_val);
       mv_tools=max_val;
       getche();

       //------ VALUE -----//

       // input matrix
       printf("\n");
       printf("VALUE: Determinants - CDS, RV, CRO, CTT, CVS, RTT");
       n=6;
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
		     if(row==col){fmcdm[row][col]=1.0;}
		     else{
			//printf("Cell [%d, %d] :",row+1,col+1);
			//scanf("%f",&fmcdm[row][col]);
			fmcdm[row][col]=(random(9)+1)*1.0;
		     }
		}
       }
       // display the matrix data
       //clrscr();
       printf("\n");
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f ",fmcdm[row][col]);
		}
		printf("\n");
       }
       printf("\n");
       printf("---------------------------");
       printf("\n");
       printf("Normalizing data ...");
       printf("\n");
       //getche();
       // normalization of input matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			maxval=max(fmcdm[row][col],fmcdm[col][row]);
			normalized[row][col]=fmcdm[row][col]/maxval;
		}
       }
       // display normalized matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f  ",normalized[row][col]);
		}
		printf("\n");
       }
       printf("Press any key to continue ...");
       getche();
       // computing minimum of each row
       for(row=0;row<=(n-1);row++)
       {
		tmin=1000.0;
		for(col=0;col<=(n-1);col++)
		{
			if(normalized[row][col]<tmin){tmin=normalized[row][col];}
		}
		fprimex[row]=tmin;
		//printf("\n");
       }
       // displaying fprimex row matrix
       printf("\n");

       for(row=0;row<=(n-1);row++)
       {
		printf("%3.2f ",fprimex[row]);
       }
       printf("\n");
       printf("Press any key to continue ...");
       getche();

       printf("\n");
       max_val=0.0;
       for(row=0;row<=(n-1);row++)
       {
		if(fprimex[row]>max_val){max_val=fprimex[row];}
       }
       printf("Highest maturity found: %3.2f",max_val);
       mv_value=max_val;
       getche();
       //------ VENDORS -----//

       // input matrix
       printf("\n");
       printf("VENDORS: Determinants - AVL, MMS, VCN, VQN, VRN, VRG");
       n=6;
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
		     if(row==col){fmcdm[row][col]=1.0;}
		     else{
			//printf("Cell [%d, %d] :",row+1,col+1);
			//scanf("%f",&fmcdm[row][col]);
			fmcdm[row][col]=(random(9)+1)*1.0;
		     }
		}
       }
       // display the matrix data
       //clrscr();
       printf("\n");
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f ",fmcdm[row][col]);
		}
		printf("\n");
       }
       printf("\n");
       printf("---------------------------");
       printf("\n");
       printf("Normalizing data ...");
       printf("\n");
       //getche();
       // normalization of input matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			maxval=max(fmcdm[row][col],fmcdm[col][row]);
			normalized[row][col]=fmcdm[row][col]/maxval;
		}
       }
       // display normalized matrix
       for(row=0;row<=(n-1);row++)
       {
		for(col=0;col<=(n-1);col++)
		{
			printf("%3.2f  ",normalized[row][col]);
		}
		printf("\n");
       }
       printf("Press any key to continue ...");
       getche();
       // computing minimum of each row
       for(row=0;row<=(n-1);row++)
       {
		tmin=1000.0;
		for(col=0;col<=(n-1);col++)
		{
			if(normalized[row][col]<tmin){tmin=normalized[row][col];}
		}
		fprimex[row]=tmin;
		//printf("\n");
       }
       // displaying fprimex row matrix
       printf("\n");

       for(row=0;row<=(n-1);row++)
       {
		printf("%3.2f ",fprimex[row]);
       }
       printf("\n");
       printf("Press any key to continue ...");
       getche();

       printf("\n");
       max_val=0.0;
       for(row=0;row<=(n-1);row++)
       {
		if(fprimex[row]>max_val){max_val=fprimex[row];}
       }
       printf("Highest maturity found: %3.2f",max_val);
       mv_vendor=max_val;
       getche();
       mv=(mv_customer+mv_organization+mv_policy+mv_process+mv_staff+mv_tools+mv_tools+mv_value+mv_vendor);
       printf("\n");
       printf("The maturity value : %3.2f",mv);
       printf("\n");
       if((mv>=0.0)&&(mv<=2.67))
	{	printf("Maturity Level E");
		printf("\nCore corruptency found, No procurement strategy practised and procurement as simple purchasing");
	}
       else if((mv>=2.68)&&(mv<=4.00))
	{	printf("Maturity Level D");
		printf("\nEmployee engagement found with executive support");
	}
       else if((mv>=4.01)&&(mv<=5.33))
	{	printf("Maturity Level C");
		printf("\nInternally integrated procurement practised");
	}
       else if((mv>=5.34)&&(mv<=6.67))
	{
		printf("Maturity Level B");
		printf("\nSome degree of automation exists, Suppliers & Customers integrated in value chain");
	}
       else if((mv>=6.68)&&(mv<=8.00))
	{	printf("Maturity Level A");
		printf("\nSound practice found, procurement as strategic bussiness goal");
	}
	printf("\n");
	printf("Press any key to return to Main Menu ...");
	getche();
	display_menu();
}
void help()
{
	clrscr();
	gotoxy(20,10);
	printf("Help profile is under construction ...");
	getche();
	display_menu();
}
void about()
{
	clrscr();
	gotoxy(10,6);printf("This software has been developed");
	gotoxy(10,7);printf("               by               ");
	gotoxy(10,8);printf("       Md. Ashek-Al-Aziz        ");
	getche();
	display_menu();
}