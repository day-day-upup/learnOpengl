# OpenGL 图元绘制模式（Primitive Types）

在 OpenGL 中，`glBegin()` / `glDrawArrays()` / `glDrawElements()` 等函数通过指定**图元模式（Primitive Mode）** 来决定如何将顶点数据解释为几何图形。以下是常用模式及其含义：

| 模式                | 含义说明 |
|---------------------|--------|
| `GL_POINTS`         | 每个顶点独立绘制为一个点。 |
| `GL_LINES`          | 每两个顶点组成一条**独立的线段**（顶点 0-1、2-3、4-5……互不相连）。 |
| `GL_LINE_STRIP`     | 所有顶点按顺序连接成一条**连续的折线**（0-1-2-3-4……）。 |
| `GL_LINE_LOOP`      | 类似 `GL_LINE_STRIP`，但**首尾相连**，形成闭合折线（0-1-2-…-n-0）。 |
| `GL_TRIANGLES`      | 每三个顶点组成一个**独立的三角形**（0-1-2、3-4-5、6-7-8……）。 |
| `GL_TRIANGLE_STRIP` | 高效绘制**连续三角形带**：第 i 个三角形由顶点 (i, i+1, i+2) 构成，共享边，节省顶点数量。 |

void glDrawArrays(GLenum mode, GLint first, GLsizei count);

mode：告诉 OpenGL 你要画什么类型的图形。

first：从顶点数组的第几个顶点开始画。

count：要画多少个顶点。