#ifndef __RG_MATRIX3D_H__
#define __RG_MATRIX3D_H__

class  RgMatrix3D
{
public:
	RgMatrix3D();
	~RgMatrix3D(){};

public:
	double	m_mat[4][4];
	double	m_MathTol;

public:
	// this matrix를 Zero matrix로 설정한다.
	void	ZeroMat();

	// this matrix를 Identity Matrix로 설정한다.
	void	Identify();

	// this matrix의 determinant가 zero이면 TRUE를 리턴하고,
	// 아니면 FALSE를 리턴한다.
	int		IsZeroDet();

	// this matrix가 단위 행렬이면 TRUE를 리턴하고,
	// 아니면 FALSE를 리턴한다.
	int		IsIdentity();

	// this matrix 값을 입력된 값으로 설정한다.
	void	Set( double t00, double t01, double t02, double t03,
				 double t10, double t11, double t12, double t13,
				 double t20, double t21, double t22, double t23,
				 double t30, double t31, double t32, double t33 );

	// this matrix를 b값으로 설정한다.
	const	RgMatrix3D&	operator=( const RgMatrix3D &b );

	// this matrix와 b값을 더한 matrix를 리턴한다.
	RgMatrix3D	operator+( const RgMatrix3D &b );

	// this matrix에서 b를 뺀 matrix를 리턴한다.
	RgMatrix3D	operator-( const RgMatrix3D &b );

	// this matrix에 factor를 곱한 matrix를 리턴한다.
	RgMatrix3D	operator*( const double &factor );//	scaling

	// a matrix에 factor를 곱한 matrix를 리턴한다.
	friend	 RgMatrix3D	operator*( const double &factor, const RgMatrix3D &a );//	scaling

	// this matrix를 factor만큼 나눈 matrix를 리턴한다.
	RgMatrix3D	operator/( const double &factor );//	scaling

	// this matrix에 b를 곱한 matrix를 리턴한다.
	RgMatrix3D	operator*( const RgMatrix3D &b );//	Dot Product

	// mat에 pt를 곱한 점을 리턴한다.
	friend	 RgPoint	operator*( const RgMatrix3D &mat, const RgPoint &pt );

	// pt에 matrix를 곱한 점을 리턴한다.
	friend	 RgPoint	operator*( const RgPoint &pt, const RgMatrix3D &mat );

	// matrix의 (i,j)값을 리턴한다.
    double	operator ()  (int i, int j) const;

	// matrix의 (i,j) reference를 리턴한다.
    double&	operator ()  (int i, int j);

	// this matrix의 역행렬을 리턴한다.
	RgMatrix3D	Inverse();

	// this matrix를 이동값이 (tx, ty, tz)인 translation matrix로 만든다.
	void	Translate( double tx, double ty, double tz );

	// this matrix를 fixed를 중심으로 (sx, sy, sz)만큼 확대/축소한 scale matrix로 만든다.
	void	Scale( RgPoint& fixed, double sx, double sy, double sz );

	// this matrix를 pivot점을 지나면서 방향벡터가 axis인 직선을 기준으로 angle만큼 회전하는 matrix로 만든다.
	// angle은 단위가 radian이다.
	void	Rotate( RgPoint& pivot, RgPoint& axis, double angle );

	// this matrix를 pivot점을 지나면서 방향벡터가 axis축과 평행한 직선을 기준으로 angle만큼 회전하는 matrix로 만든다.
	// angle은 단위가 radian이다.
	// axis = 'X', 'Y', or 'Z'
	void	Rotate( RgPoint& pivot, TCHAR axis, double angle );

	void	RotateX(RgPoint& pivot, double angle);
	void	RotateY(RgPoint& pivot, double angle);
	void	RotateZ(RgPoint& pivot, double angle);

	// this matrix를 x=0인 평면을 기준으로 mirror를 수행하는 matrix로 지정한다.
	void	MirrorX(); // x = 0 plane

	// this matrix를 y=0인 평면을 기준으로 mirror를 수행하는 matrix로 지정한다.
	void	MirrorY(); // y = 0 plane

	// this matrix를 z=0인 평면을 기준으로 mirror를 수행하는 matrix로 지정한다.
	void	MirrorZ(); // z = 0 plane
};

inline double
RgMatrix3D::operator () (int row, int column) const
{
    return m_mat[row][column];
}

inline double&
RgMatrix3D::operator () (int row, int column)
{
    return m_mat[row][column];
}


#endif
